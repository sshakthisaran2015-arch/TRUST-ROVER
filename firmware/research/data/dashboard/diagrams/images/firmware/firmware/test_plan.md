
# TRUST-ROVER - Experimental Test Plan

## 1. Research Purpose

Evaluate whether the TARS system can identify sensor disagreements and respond appropriately.

## 2. Test Scenarios

### Test 1: Clear Path
- Ultrasonic distance: 60 cm
- IR sensors: No obstacle
- Expected response: Normal mode

### Test 2: Obstacle Detection
- Ultrasonic distance: 15 cm
- IR sensors: Obstacle detected
- Expected response: Cautious mode

### Test 3: Sensor Disagreement
- Ultrasonic distance: 60 cm
- IR sensor: Obstacle detected
- Expected response: Cautious mode

### Test 4: Invalid Distance
- Ultrasonic distance: 0 cm
- Expected response: Safe stop

### Test 5: Close Obstacle
- Ultrasonic distance: 10 cm
- IR sensors: No obstacle
- Expected response: Cautious mode

## 3. Performance Measurements

- Sensor disagreement detection rate
- False alarm rate
- Response time
- Unnecessary stop count
- Navigation success rate

## 4. Research Comparison

Compare:

A. Conventional sensor-based navigation.

B. TARS-based uncertainty-aware navigation.

## 5. Data Integrity

All physical experiment results must come from actual robot tests.

Simulated test data must be labelled separately.

## 6. Current Status

Experimental test plan prepared.
Physical validation pending.
