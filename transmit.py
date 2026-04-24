import serial
import time
import sys

# Change this to match your Transmitter Arduino COM port (e.g., 'COM3', 'COM4')
PORT = 'COM3'
BAUD = 9600

def transmit_text(text, port_name):
    try:
        print(f"\nConnecting to Transmitter on {port_name}...")
        ser = serial.Serial(port_name, BAUD, timeout=2)
        print("Connected! Waiting 2 seconds for Arduino to reset...")
        time.sleep(2) # Give Arduino time to auto-reset on connect

        # 1. Trigger the SYNC pulse using the magic trigger '~'
        print("\nSending SYNC command ('~') to Arduino...")
        ser.write(b'~')
        ser.flush()

        print("Waiting for Arduino to finish local 3-second laser SYNC...")
        
        # Wait for "SYNC_DONE" signal from Arduino
        while True:
            line = ser.readline().decode('utf-8', errors='ignore').strip()
            if line:
                print(f"[Arduino Log]: {line}")
            if "SYNC_DONE" in line:
                break
        
        print("\n--- SYNC COMPLETE! STARTING UNLIMITED TEXT STREAM ---\n")
        
        total_chars = len(text)
        
        for i, char in enumerate(text):
            # Send exactly 1 character
            ser.write(char.encode('utf-8', errors='ignore'))
            ser.flush()
            
            # Wait for Arduino to say it's done physically transmitting the character
            while True:
                line = ser.readline().decode('utf-8', errors='ignore').strip()
                if "CHAR_DONE" in line:
                    break
            
            # Print progress cleanly
            progress = ((i + 1) / total_chars) * 100
            clean_char = char if char != '\n' else '\\n'
            sys.stdout.write(f"\rProgress: {i+1}/{total_chars} chars ({progress:.1f}%) sent. Sending: '{clean_char}'")
            sys.stdout.flush()

        print("\n\n>>> Transmission completely finished! You can unplug/close now.")
        ser.close()

    except Exception as e:
        print(f"\nERROR: {e}")
        print("\nTroubleshooting Tips:")
        print(" 1. Make sure the Serial Monitor in Arduino IDE is CLOSED! (Only 1 app can use a COM port at a time)")
        print(f" 2. Make sure your Transmitter Arduino is actually on {PORT}. Change the PORT variable inside transmit.py if needed.")

if __name__ == "__main__":
    print("========================================")
    print("  LASER TRANSMITTER - PYTHON STREAMER   ")
    print("========================================")
    print("You can paste a huge block of text below (e.g. an essay!).")
    print("Press Enter on an EMPTY line when you are finished typing/pasting:\n")
    
    # Read multiline input
    lines = []
    while True:
        try:
            line = input()
            if line == "":
                break
            lines.append(line)
        except EOFError:
            break
            
    text_to_send = "\n".join(lines)
    
    if len(text_to_send) > 0:
        transmit_text(text_to_send, PORT)
    else:
        print("No text entered!")
