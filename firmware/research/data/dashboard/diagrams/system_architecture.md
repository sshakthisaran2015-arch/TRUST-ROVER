
# TRUST-ROVER System Architecture

## System Overview

```mermaid
flowchart TD
    A[Ultrasonic Sensor] --> D[Sensor Data Collection]
    B[Left IR Sensor] --> D
    C[Right IR Sensor] --> D

    D --> E[Data Validation]
    E --> F[TARS Trust Estimation]

    F --> G[Sensor Disagreement Detection]
    G --> H[Adaptive Decision Engine]

    H --> I[Normal Mode]
    H --> J[Cautious Mode]
    H --> K[Safe Stop Mode]

    I --> L[Motor Controller]
    J --> L
    K --> L

    L --> M[Autonomous Rover]

    F --> N[Research Data Logger]
    H --> N
```

## Main Modules

### 1. Sensor Layer
Collects distance and obstacle information.

### 2. Data Validation
Checks whether measurements are valid.

### 3. TARS Intelligence
Estimates sensor reliability and identifies disagreements.

### 4. Decision Engine
Selects the robot's operating mode.

### 5. Motor Control
Executes the selected movement behaviour.

### 6. Research Logger
Records sensor information and decisions.

## Development Status

Initial proposed architecture.
Physical integration pending.
