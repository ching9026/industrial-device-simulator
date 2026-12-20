# Industrial Device Simulator

A C++20 console application for simulating motors and cameras on Windows. Start a conveyor motor, watch its speed and temperature change, and see how the system responds to overheating or a manual stop. The console uses Traditional Chinese.

This is a software simulation. The emergency stop operates on simulated devices only.

## Build and run

1. Open [Project33.slnx](Project33.slnx) in Visual Studio with Desktop development with C++ and the MSVC v145 toolset installed.
2. Select **Debug | x64** and build the solution. The project selects C++20.
3. Set the debugger working directory to `$(ProjectDir)` to load [device.txt](Project33/device.txt). For a disposable demo, copy that file to a separate working directory and run there.
4. Keep `TEST_MODE = false` in [Main.cpp](Project33/Main.cpp) and press **Ctrl+F5**. The console runs locally without an API server.

**Data handling.** Exit with option 3 to save. The program rewrites `device.txt` in the working directory, including when the input contained invalid rows that were skipped. Back up any data you want to keep. Logs append to `device.log`.

## Try the emergency stop

| Input | What to observe |
| --- | --- |
| 7 | Find ConveyorMotor, ID 105, in the sample data. |
| 0 then 105 | Start the motor. Wait a few seconds. |
| 7 | Compare actual RPM to the target and check the runtime. |
| 14 then 7 | The system displays EMERGENCY STOP and the motor is idle. |
| 0 then 105 | The system blocks the start request. |
| 15 then 7 | The system returns to NORMAL. The motor remains idle. |
| 0 then 105 | A manual start resumes operation. |
| 16 then 105 | Inspect fault counts and maintenance status. |
| 3 | Stop the workers, save the devices and exit. |

Other commands include status (1), stop (2), manual fault (4), reset (5), add (6), log history (8), delete (9), sort (10), update (11), configure automatic recovery (12) and reset retries (13).

## Architecture

```mermaid
flowchart TD
    UI[Console and Utils] --> M[DeviceManager]
    S[Simulation worker] -->|simulateAll| M
    W[Monitor worker] -->|getStatistics| M
    M -->|owns via unique_ptr| D[Device]
    D --> Motor
    D --> Camera
    M --> Storage
    Storage --> F[device.txt]
    D --> Logger
    W --> Logger
    Logger --> L[device.log]
```

[DeviceManager](Project33/DeviceManager.cpp) owns the devices and protects shared access with a mutex. Each simulation pass updates the device, attempts recovery if permitted, then checks maintenance. The monitor takes a snapshot of state counts before writing to the log. Logging uses a separate mutex.

### Worker lifecycle

```mermaid
sequenceDiagram
    participant C as Main
    participant S as Simulation
    participant M as Monitor
    C->>C: Load devices
    C->>S: Start with shared manager
    C->>M: Start with read-only manager access
    par Console
        C->>C: Process commands until exit
    and Simulation
        S->>S: Update devices and sleep 1 s
    and Monitoring
        M->>M: Log counts and sleep 5 s
    end
    C->>C: Set atomic running flag to false
    M-->>C: Join monitor
    S-->>C: Join simulation
    C->>C: Save devices
```

Both workers sleep outside the device lock. Exit can take a few seconds while a sleeping worker finishes its current interval.

## Device states and recovery

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> RUNNING: Successful start
    RUNNING --> IDLE: Stop or emergency stop
    RUNNING --> ERROR: Overheat or manual fault
    ERROR --> IDLE: Reset
    IDLE --> ERROR: Automatic restart failed
```

- At 80 °C the device enters ERROR. Inactive devices cool toward 30 °C.
- Automatic recovery defaults to off. An eligible overheat requires a temperature at or below 60 °C, a 10-second cooldown and an available retry. Recovery resets the fault and attempts a start. Failure restores the fault and restarts the timer.
- Each attempt consumes one of three retries, including a successful attempt. Manual faults are excluded. Emergency stop cancels recovery and blocks starts and additions. Release alone never restarts equipment.
- Maintenance is flagged at 120 seconds of runtime, five overheats or three failed recoveries. The warning is advisory.

## Storage format

[Storage.cpp](Project33/Storage.cpp) accepts both four-field legacy records and eleven-field records with history.

```text
Motor,105,ConveyorMotor,3000
Camera,203,InspectionCamera,3840x2160,80.5,2,2,0,1,0,0
```

Fields are type, ID, name, RPM or resolution, runtime in seconds, total faults, overheats, manual faults, successful recoveries, failed recoveries and automatic recovery enabled (0 or 1). Avoid commas and line breaks in values. Loaded devices start in IDLE. Temperature, live output, retry count and emergency stop state are transient.

## Regression tests

Set `TEST_MODE = true` in [Main.cpp](Project33/Main.cpp), rebuild and run. [Test.cpp](Project33/Test.cpp) runs before the interactive application starts. Exit code 0 indicates success. Restore the flag to false for normal use.

| Suite | Checks |
| --- | ---: |
| Device | 10 |
| DeviceManager | 26 |
| Simulation | 16 |
| Recovery | 16 |
| Maintenance | 11 |
| Emergency stop | 15 |
| Storage | 20 |
| **Total** | **114** |

The recorded local run passed all seven suites in 11.32 seconds, including an 11-second cooldown wait. Storage tests use temporary files. Device events can still append to the local log. The suite checks acceptance of sort commands, but does not verify the resulting order or stress-test concurrent operations.
