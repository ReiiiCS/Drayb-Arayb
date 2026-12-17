const int NUM_SENSORS = 12;
const int SENSOR_PINS[] = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13};

int sensorStates[NUM_SENSORS];
bool sensorTriggered = false;

void setup() {
  Serial.begin(9600);
  
  // Set up pull-up resistors for all sensors
  for (int i = 0; i < NUM_SENSORS; i++) {
    pinMode(SENSOR_PINS[i], INPUT_PULLUP);
  }
  
  // Initialize sensor states array
  memset(sensorStates, HIGH, sizeof(sensorStates));
}

void loop() {
  // Read sensor states
  for (int i = 0; i < NUM_SENSORS; i++) {
    int state = digitalRead(SENSOR_PINS[i]);
    sensorStates[i] = !state; // Invert the state since IR sensors are active LOW
    
    // Check if this sensor has been triggered
    if (!sensorStates[i]) {
      sensorTriggered = true;
    }
  }
  
  // Only output to serial monitor if a sensor was triggered
  if (sensorTriggered) {
    Serial.print(" ");
    for (int i = 0; i < NUM_SENSORS; i++) {
      Serial.print(sensorStates[i]);
      if (i < NUM_SENSORS - 1) {
        Serial.print(", ");
      }
    }
    Serial.println();
    sensorTriggered = false; // Reset trigger flag
  }
  
  delay(50); // Short delay between readings
}
