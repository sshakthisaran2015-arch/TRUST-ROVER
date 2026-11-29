
/*
  TRUST-ROVER
  TARS Experimental Test Program
  Version 0.1
*/

struct TestCase {
  const char* name;
  float distance;
  bool leftIR;
  bool rightIR;
};

TestCase tests[] = {
  {"Clear Path", 60, false, false},
  {"Obstacle Detected", 15, true, true},
  {"Sensor Disagreement", 60, true, false},
  {"Invalid Distance", 0, false, false},
  {"Close Obstacle", 10, false, false}
};

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("================================");
  Serial.println("TRUST-ROVER EXPERIMENTAL TEST");
  Serial.println("================================");
}

void loop() {
  int totalTests = sizeof(tests) / sizeof(tests[0]);

  for (int i = 0; i < totalTests; i++) {

    Serial.println();
    Serial.print("TEST: ");
    Serial.println(tests[i].name);

    Serial.print("Distance: ");
    Serial.println(tests[i].distance);

    Serial.print("Left IR: ");
    Serial.println(tests[i].leftIR);

    Serial.print("Right IR: ");
    Serial.println(tests[i].rightIR);

    Serial.println("Test input recorded.");
    delay(1500);
  }

  Serial.println();
  Serial.println("All test inputs processed.");
  Serial.println("================================");

  delay(5000);
}
