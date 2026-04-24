// ============================================================
//  LASER RECEIVER ARDUINO
//  - A0 : Solar panel analog input
//  - Waits for a 3-second SYNC pulse (laser ON continuously)
//  - Then reads bits at 1 bit/second, MSB first, 8 bits per char
//  - Prints each received character + the final message
//    to Serial Monitor (open at 9600 baud to see output)
// ============================================================

#define SOLAR_PIN A0
#define BIT_DURATION 10  // ms (Ultra Fast Mode - 100 bits/sec)
#define SYNC_MIN_MS 2500 // accept sync if HIGH for at least this long
#define THRESHOLD 512 // tune: 0-1023; raise if ambient light causes false reads
#define DEBUG_LOGS 0  // Set to 0 for unlimited clean text streaming (Python mode)

// ------------------------------------------------------------------
//  readLaser()  →  1 if laser is ON, 0 if OFF
// ------------------------------------------------------------------
int readLaser() { return (analogRead(SOLAR_PIN) > THRESHOLD) ? 1 : 0; }

// ---- Precise Microsecond Delay ----
void preciseDelay(unsigned long ms) {
  unsigned long start = micros();
  unsigned long wait_us = ms * 1000UL;
  while (micros() - start < wait_us) {
    // idle
  }
}

// ------------------------------------------------------------------
//  detectSync()
//  Blocks until a HIGH pulse longer than SYNC_MIN_MS is seen.
//  Returns after the laser goes LOW again (end of sync).
//  This is the ONLY trigger that starts data reception — the
//  receiver does nothing until it sees this long pulse.
// ------------------------------------------------------------------
void detectSync() {
  Serial.println("Waiting for SYNC pulse (3s laser ON)...");
  Serial.println(
      "Make sure laser is aimed at solar panel, then send from transmitter.");
  Serial.println();

  while (true) {
    // Wait for laser to turn ON
    while (readLaser() == 0) { /* idle */
    }

    // Laser just went HIGH — start timing
    unsigned long highStart = millis();

    // Keep timing while it stays HIGH
    while (readLaser() == 1) { /* wait */
    }

    unsigned long duration = millis() - highStart;

    if (duration >= SYNC_MIN_MS) {
      // Valid sync pulse detected!
      Serial.print("SYNC detected! (pulse was ");
      Serial.print(duration);
      Serial.println("ms)");
      Serial.println("Starting data reception...");
      Serial.println();
      return; // exit and start reading data
    } else {
      // Too short — just noise or a data bit, ignore
      Serial.print("Short pulse (");
      Serial.print(duration);
      Serial.println("ms) — not a sync, still waiting...");
    }
  }
}

// ------------------------------------------------------------------
//  receiveChar()
//  Reads exactly 8 bits (MSB first) by sampling the laser
//  in the MIDDLE of each bit window.
//  Called once per character after sync is confirmed.
// ------------------------------------------------------------------
char receiveChar() {
  char c = 0;
  if (DEBUG_LOGS) Serial.print("  Bits: ");

  for (int i = 7; i >= 0; i--) {
    // We are already exactly in the MIDDLE of the bit!
    int bit = readLaser();
    c |= (bit << i);
    if (DEBUG_LOGS) Serial.print(bit);
    
    // Jump forward by one entire bit duration to land in the middle of the NEXT bit.
    // EXCEPT for the last bit (i=0). We skip the delay on the last bit so we can 
    // exit this function quickly and safely capture the ending gap!
    if (i > 0) {
      preciseDelay(BIT_DURATION);
    }
  }

  if (DEBUG_LOGS) {
    Serial.print("  ->  '");
    Serial.print(c);
    Serial.println("'");
  }
  return c;
}

// ------------------------------------------------------------------
//  setup()
// ------------------------------------------------------------------
void setup() {
  Serial.begin(9600);

  Serial.println("======================================");
  Serial.println("       LASER RECEIVER READY");
  Serial.println("======================================");
  Serial.println("HOW TO USE:");
  Serial.println("  1. Keep this Serial Monitor open.");
  Serial.println("  2. Power on transmitter Arduino.");
  Serial.println("  3. Type message in TRANSMITTER's Serial");
  Serial.println("     Monitor and press Enter.");
  Serial.println("  4. Received message will appear below.");
  Serial.print("  THRESHOLD = ");
  Serial.println(THRESHOLD);
  Serial.println("--------------------------------------");
  Serial.println();
}

// ------------------------------------------------------------------
//  loop()
//  Full receive cycle:
//    1. Wait for SYNC
//    2. Skip the transmitter's 2s post-sync gap
//    3. Read characters using pure timing instead of polling
//    4. Detect end-of-message via silence (null byte 0x00)
//    5. Print the assembled message, go back to step 1
// ------------------------------------------------------------------
void loop() {

  // ---- Step 1: Block until sync ----
  detectSync();

  // ---- Step 2: Skip the 2s gap the transmitter inserts after sync ----
  delay(2000);

  // ---- Step 3: Read characters synced via START BIT ----
  if (DEBUG_LOGS) Serial.println("Receiving characters:");

  while (true) {
    // 0. Ensure we are in the Inter-Character GAP (Laser LOW).
    // Because we exited receiveChar() at the middle of Bit 0, Laser might still be sending Bit 0.
    // This perfectly catches the transmitter pulling it LOW for the gap transition.
    while (readLaser() == 1) { /* idle */ }

    // 1. Wait for the START BIT (Laser going HIGH).
    // If it stays LOW for >2.5s, it means the transmission completely ended.
    unsigned long silenceStart = millis();
    bool stream_ended = false;
    
    while (readLaser() == 0) {
      if (millis() - silenceStart > 2500) {
        stream_ended = true;
        break;
      }
    }
    
    if (stream_ended) {
      break; 
    }

    // 2. We are now at the EXACT beginning of the START BIT.
    // We must skip the start bit length (1.0) and land precisely in the 
    // middle of the very first data bit (0.5). Total delay = 1.5 * duration
    preciseDelay(BIT_DURATION + (BIT_DURATION / 2));

    // 3. Sample exactly 8 data bits
    char c = receiveChar();

    if (c >= 32 && c <= 126) { // printable ASCII only
      if (!DEBUG_LOGS) {
         Serial.print(c);
      }
    }
  }

  // ---- Step 4: Stream End ----
  if (DEBUG_LOGS) {
    Serial.println();
    Serial.println("======================================");
    Serial.println("  STREAM RECEPTION FINISHED");
    Serial.println("======================================");
  } else {
    Serial.println(); // newline after the streamed text is done
  }
  
  if (DEBUG_LOGS) {
    Serial.println();
    Serial.println("Listening for next SYNC...");
    Serial.println();
  }
}