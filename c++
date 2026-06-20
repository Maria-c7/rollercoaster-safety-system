#include <Servo.h>
const float trackLength = 1.20;       
const unsigned long stallLimit = 3000; 


// --- PIN ASSIGNMENTS ---
const int sensorEntry = 2; // Sensor A (Start)
const int sensorExit = 3;  // Sensor B (End)
const int servoPin = 9;    // Gate Motor
const int greenLED = 10;
const int redLED = 11;

Servo gate;
unsigned long startTime = 0;
bool carIsOnTrack = false;

void setup() {
  Serial.begin(9600);
  pinMode(sensorEntry, INPUT);
  pinMode(sensorExit, INPUT);
  pinMode(greenLED, OUTPUT);
  pinMode(redLED, OUTPUT);
  
  gate.attach(servoPin);
  
  gate.write(0);                // Gate Open
  digitalWrite(greenLED, HIGH); // Green ON
  digitalWrite(redLED, LOW);    // Red OFF
  Serial.println("--- SYSTEM ONLINE ---");
  Serial.println("Status: Ready for Launch");
}

void loop() {
  

  if (digitalRead(sensorEntry) == LOW && !carIsOnTrack) {
    startTime = millis(); // Start the stopwatch
    carIsOnTrack = true;
    
    gate.write(90);               // CLOSE GATE
    digitalWrite(greenLED, LOW);  // Green OFF
    digitalWrite(redLED, HIGH);   // Red ON
    
    Serial.println("EVENT: Car Launched!");
    Serial.println("ACTION: Station Locked - No Entry Allowed.");
    delay(500); 
  }

  
  if (carIsOnTrack && (millis() - startTime > stallLimit)) {
    Serial.println("WARNING: STALL DETECTED! Car has not reached exit.");
    
  
    digitalWrite(redLED, (millis() / 200) % 2); 
  }

  if (digitalRead(sensorExit) == LOW && carIsOnTrack) {
    unsigned long travelTime = millis() - startTime;
    
    float averageSpeed = trackLength / (travelTime / 1000.0);

    Serial.println("--- SUCCESS ---");
    Serial.print("Time to Finish: "); Serial.print(travelTime / 1000.0); Serial.println("s");
    Serial.print("Average Velocity: "); Serial.print(averageSpeed); Serial.println(" m/s");

  
    carIsOnTrack = false;
    gate.write(0);                // OPEN GATE
    digitalWrite(greenLED, HIGH); // Green ON
    digitalWrite(redLED, LOW);    // Red OFF
    
    Serial.println("Status: Block Clear. Next car authorized.");
    delay(2000); 
  }
}
