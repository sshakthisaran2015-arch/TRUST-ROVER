
/*
  TRUST-ROVER
  TARS - Trust-Aware Reliability System

  Version: 0.1
  Platform: ESP32
  Purpose: Initial sensor reliability algorithm prototype

  This version uses test data.
  Physical sensor integration comes next.
*/

struct SensorData {
  float ultrasonicDistance;
  bool irLeft;
  bool irRight;
};

enum RobotMode {
  NORMAL,
  CAUTIOUS,
  SAFE_STOP
};

float ultrasonicTrust = 100.0;
float irTrust = 100.0;

bool previousIRLeft = false;
bool previousIRRight = false;

float calculateUltrasonicTrust(float distance) {
  if (distance <= 0 || distance > 400) {
    return 0;
  }
  return 100;
}

float calculateIRTrust(bool current, bool previous) {
  if (current != previous) {
    return 70;
  }
  return 100;
}

RobotMode analyzeSensors(SensorData data) {

  ultrasonicTrust =
    calculateUltrasonicTrust(data.ultrasonicDistance);

  irTrust = (
    calculateIRTrust(data.irLeft, previousIRLeft) +
    calculateIRTrust(data.irRight, previousIRRight)
  ) / 2.0;

  previousIRLeft = data.irLeft;
  previousIRRight = data.irRight;

  bool ultrasonicObstacle =
    data.ultrasonicDistance > 0 &&
    data.ultrasonicDistance < 25;

  bool irObstacle = data.irLeft || data.irRight;

  bool disagreement =
    ultrasonicTrust > 0 &&
    (ultrasonicObstacle != irObstacle);

  Serial.println("\n--- TARS ANALYSIS ---");

  Serial.print("Ultrasonic trust: ");
  Serial.println(ultrasonicTrust);

  Serial.print("IR trust: ");
  Serial.println(irTrust);

  Serial.print("Sensor disagreement: ");
  Serial.println(disagreement ? "YES" : "NO");

  if (ultrasonicTrust == 0 || irTrust < 50) {
    return SAFE_STOP;
  }

  if (disagreement) {
    return CAUTIOUS;
  }

  if (ultrasonicObstacle || irObstacle) {
    return CAUTIOUS;
  }

  return NORMAL;
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("TRUST-ROVER TARS ENGINE");
  Serial.println("System initialized.");
}

void loop() {

  // Initial test data, not physical sensor readings.
  SensorData testData = {
    60.0,
    false,
    false
  };

  RobotMode mode = analyzeSensors(testData);

  Serial.print("ROBOT MODE: ");

  switch (mode) {
    case NORMAL:
      Serial.println("NORMAL");
      break;

    case CAUTIOUS:
      Serial.println("CAUTIOUS");
      break;

    case SAFE_STOP:
      Serial.println("SAFE STOP");
      break;
  }

  delay(2000);
}
