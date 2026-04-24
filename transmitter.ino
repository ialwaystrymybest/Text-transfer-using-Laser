// ============================================================
//  LASER TRANSMITTER ARDUINO
//  - Pin 13: Laser ON/OFF
//  - Streaming Mode for Unlimited Text via Python
// ============================================================

#define LASER_PIN     13
#define BIT_DURATION  10   // ms per bit (Ultra Fast Mode - 100 bits/sec)
#define SYNC_DURATION 3000   // ms for sync pulse

// ---- Precise Microsecond Delay ----
// Arduino's built-in delay() is not accurate enough for 10ms timings.
void preciseDelay(unsigned long ms) {
  unsigned long start = micros();
  unsigned long wait_us = ms * 1000UL;
  while (micros() - start < wait_us) {
    // idle
  }
}

// ---- Send a single bit (laser ON = 1, OFF = 0) ----
void sendBit(int bit) {
  digitalWrite(LASER_PIN, bit ? HIGH : LOW);
  preciseDelay(BIT_DURATION);
}

// ---- Send one ASCII character as 8 bits, MSB first ----
void sendByte(char c) {
  // START BIT: We shoot the laser HIGH for 1 bit before every character.
  // This gives the receiver a fresh "Rising Edge" to sync its clock to perfectly!
  sendBit(1);

  // Comment out serial verbose to make Python parsing clean if needed,
  // but we can leave it to inform user what's happening.
  Serial.print("  Char '");
  Serial.print(c);
  Serial.print("' -> ");
  for (int i = 7; i >= 0; i--) {
    int bit = (c >> i) & 1;
    sendBit(bit);
    Serial.print(bit);
  }
  Serial.println();
}

void setup() {
  Serial.begin(9600);
  pinMode(LASER_PIN, OUTPUT);
  digitalWrite(LASER_PIN, LOW);

  Serial.println("=============================");
  Serial.println("  LASER TRANSMITTER READY (STREAMING MODE)");
  Serial.println("=============================");
  Serial.println("To send a SYNC pulse manually, type: ~");
  Serial.println("To transmit unlimited text, use transmit.py script!");
  Serial.println("-----------------------------");
}

void loop() {
  // STREAMING MODE: Read characters one by one instantly. No 64-char limit buffer!
  if (Serial.available() > 0) {
    char c = Serial.read();

    if (c == '~') {  // Our special SYNC trigger character
      Serial.println(">>> Executing 3-Second SYNC...");
      digitalWrite(LASER_PIN, HIGH);
      delay(SYNC_DURATION);
      digitalWrite(LASER_PIN, LOW);
      delay(2000); // 2-second OFF gap after sync
      
      // Tell Python that SYNC is finished and ready for data
      Serial.println("SYNC_DONE");
    } 
    else {
      // Stream the character directly over laser
      sendByte(c);
      
      // End-of-character gap
      digitalWrite(LASER_PIN, LOW);   
      preciseDelay(BIT_DURATION / 2);
      
      // VERY IMPORTANT FOR PYTHON INTEGRATION: 
      // Tell Python that we finished physically shooting this character, 
      // so Python can safely send the next one WITHOUT overflowing the 64-byte USB buffer!
      Serial.println("CHAR_DONE");
    }
  }
}