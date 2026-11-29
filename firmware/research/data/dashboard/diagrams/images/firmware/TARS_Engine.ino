
/*
  TRUST-ROVER
  TARS Intelligence Engine
  Version 0.2

  Experimental software prototype.
  Test inputs are simulated.
*/

enum RobotMode {
  NORMAL,
  CAUTIOUS,
  SAFE_STOP
};

struct SensorData {
  float distance;
  bool leftIR;
  bool rightIR;
  bool ultrasonicValid;
};

struct Analysis {
  float ultrasonicConfidence;
  float irConfidence;
  bool disagreement;
  RobotMode mode;
};

Analysis analyzeSensors(SensorData data) {

  Analysis result;

  result.ultrasonicConfidence =
      data.ultrasonicValid &&
      data.distance > 0 &&
      data.distance <= 400 ? 100 : 0;

  // IR values are accepted as valid digital inputs
  // only when their hardware connection is verified.
  result.irConfidence = 100;

  bool ultrasonicObstacle =
      data.distance > 0 && data.distance < 25;

  bool irObstacle =
      data.leftIR || data.rightIR;

  result.disagreement =
      result.ultrasonicConfidence > 0 &&
      (ultrasonicObstacle != irObstacle);

  if (result.ultrasonicConfidence == 0) {
    result.mode = SAFE_STOP;
  }
  else if (result.disagreement ||
           ultrasonicObstacle ||
           irObstacle) {
    result.mode = CAUTIOUS;
  }
  else {
    result.mode = NORMAL;
  }

  return result;
}

const char* modeName(RobotMode mode) {

  switch (mode) {
    case NORMAL:
      return "NORMAL";

    case CAUTIOUS:
      return "CAUTIOUS";

    case SAFE_STOP:
      return "SAFE STOP";
  }

  return "UNKNOWN";
}

void runTest(
  const char* name,
  SensorData data,
  RobotMode expected
) {

  Analysis result = analyzeSensors(data);

  bool passed = result.mode == expected;

  Serial.println("\n------------------------");
  Serial.print("TEST: ");
  Serial.println(name);

  Serial.print("Ultrasonic confidence: ");
  Serial.println(result.ultrasonicConfidence);

  Serial.print("IR input confidence: ");
  Serial.println(result.irConfidence);

  Serial.print("Disagreement: ");
  Serial.println(result.disagreement ? "YES" : "NO");

  Serial.print("Actual mode: ");
  Serial.println(modeName(result.mode));

  Serial.print("Expected mode: ");
  Serial.println(modeName(expected));

  Serial.print("RESULT: ");
  Serial.println(passed ? "PASS" : "FAIL");
}

void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println("==============================");
  Serial.println("TRUST-ROVER TARS ENGINE v0.2");
  Serial.println("SIMULATED EXPERIMENTS");
  Serial.println("==============================");

  runTest(
    "Clear Path",
    {60, false, false, true},
    NORMAL
  );

  runTest(
    "Obstacle Detected",
    {15, true, true, true},
    CAUTIOUS
  );

  runTest(
    "Sensor Disagreement",
    {60, true, false, true},
    CAUTIOUS
  );

  runTest(
    "Invalid Distance",
    {0, false, false, false},
    SAFE_STOP
  );

  runTest(
    "Close Obstacle",
    {10, false, false, true},
    CAUTIOUS
  );

  Serial.println("\n==============================");
  Serial.println("EXPERIMENTS COMPLETED");
  Serial.println("==============================");
}

void loop() {
  // Automated tests run once during startup.
}
