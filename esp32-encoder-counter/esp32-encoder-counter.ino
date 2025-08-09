/*
  ESP32-Compatible Sketch for reading a single channel of an encoder.
  Project: ESP32 Single-Channel Encoder Counter
  Author: [Andrew Johnson]
  Date: August 7, 2025
  License: MIT
*/

// --- ESP32-Optimized SinglePinEncoder Class Definition ---
#ifndef SinglePinEncoder_h
#define SinglePinEncoder_h

#include "Arduino.h"

class SinglePinEncoder {
  private:
    int encoderPin;
    volatile long pulseCount;

    // This is the static ISR that will be called.
    // It receives a pointer to the specific class instance (our object) as an argument.
    static void IRAM_ATTR handleInterrupt(void* arg) {
      // Cast the void* argument back to a pointer to our class
      SinglePinEncoder* instance = static_cast<SinglePinEncoder*>(arg);
      // Now we can safely access the non-static members of the correct object
      instance->pulseCount++;
    }

  public:
    // Constructor
    SinglePinEncoder(int pin) {
      encoderPin = pin;
      pulseCount = 0;
    }

    // Call this in your setup() function
    void begin() {
      pinMode(encoderPin, INPUT_PULLUP);
      // Use attachInterruptArg to pass the 'this' pointer (a pointer to this specific object)
      // to our static ISR. This is the modern, safe way to handle interrupts in classes.
      attachInterruptArg(digitalPinToInterrupt(encoderPin), handleInterrupt, this, RISING);
    }

    long getCount() {
      long count;
      noInterrupts();
      count = pulseCount;
      interrupts();
      return count;
    }

    void reset() {
      noInterrupts();
      pulseCount = 0;
      interrupts();
    }

    void end() {
      detachInterrupt(digitalPinToInterrupt(encoderPin));
    }
};

#endif // SinglePinEncoder_h

// --- Example Usage Sketch ---

//const int ENCODER_PIN = 23; // GPIO 23 is a safe, general-purpose choice
const int ENCODER_PIN = 3; // Pin 3 is a safe choice, corresponding to D1 on the Seeed Studio XIAO ESP32C3.
SinglePinEncoder myEncoder(ENCODER_PIN);

void setup() {
  Serial.begin(115200);

  // Wait for the Serial Monitor to connect.
  // This is required for boards with native USB, like the ESP32-S3.
  // We add a 4-second timeout so the board doesn't hang forever if not connected to a PC.
  long startTime = millis();
  while (!Serial && millis() - startTime < 4000) {
    // wait for serial port to connect.
  }
  
  Serial.println("\n--- ESP32 Single Pin Encoder Test ---");
  myEncoder.begin();
  myEncoder.reset();
  Serial.println("Encoder initialized.");
  Serial.print("Reading from GPIO: ");
  Serial.println(ENCODER_PIN);
}

void loop() {
  long currentCount = myEncoder.getCount();
  Serial.print("Encoder Count: ");
  Serial.println(currentCount);
  delay(200);
}
