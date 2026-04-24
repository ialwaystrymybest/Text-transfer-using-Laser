import serial
import sys

# Change this to match your Receiver Arduino COM port (e.g., 'COM4')
PORT = 'COM8'
BAUD = 9600


def receive_text(port_name):
    try:
        print(f"\nConnecting to Receiver on {port_name}...")
        ser = serial.Serial(port_name, BAUD, timeout=1)
        print("Connected! Waiting for Laser transmission to begin...\n")
        print("--------------------------------------------------")

        while True:
            # Read character by character exactly as Arduino streams them!
            char_bytes = ser.read(1)

            if char_bytes:
                char = char_bytes.decode('utf-8', errors='ignore')
                # Print directly to the python terminal without any extra newlines
                sys.stdout.write(char)
                sys.stdout.flush()

    except KeyboardInterrupt:
        print("\n\nStopped listening. Closed connection.")
        if 'ser' in locals():
            ser.close()
    except Exception as e:
        print(f"\nERROR: {e}")
        print("\nTroubleshooting Tips:")
        print(
            " 1. Make sure the Serial Monitor in Arduino IDE is CLOSED for the Receiver port! (Only one app can use it)")
        print(
            f" 2. Make sure your Receiver Arduino is actually on {PORT}. Change the PORT variable inside receive.py if needed.")


if __name__ == "__main__":
    print("========================================")
    print("    LASER RECEIVER - PYTHON TERMINAL    ")
    print("========================================")
    print("Press Ctrl+C to stop listening.")

    receive_text(PORT)