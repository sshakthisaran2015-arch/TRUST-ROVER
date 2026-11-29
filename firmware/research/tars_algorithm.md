# TARS – Trust-Aware Reliability System

## 1. Purpose

TARS is the decision-making system used by TRUST-ROVER.

Its purpose is to evaluate sensor information before the robot makes a navigation decision.

## 2. Processing Stages

1. Sensor Data Collection
2. Data Validation
3. Sensor Reliability Evaluation
4. Sensor Disagreement Detection
5. Adaptive Decision Making
6. Decision Logging

## 3. Operating Modes

### NORMAL
Sensor readings pass the current validation checks.

### CAUTIOUS
Sensor readings indicate an obstacle or disagreement.

### SAFE STOP
The required sensor information is invalid or unavailable.

## 4. Research Objective

The research objective is to investigate whether a robot can make safer navigation decisions by evaluating the reliability of its sensor information.

## 5. Current Development Status

- TARS v0.2 is an initial software prototype.
- Current scenarios use simulated sensor inputs.
- Physical sensor integration is pending.
- Reliability estimation will be improved in future versions.
- Experimental results will be added only after actual testing.
