import serial
import serial.tools.list_ports
from flask import Flask, render_template
from flask_socketio import SocketIO
import threading
import re # Add Rehex

app = Flask(__name__)
socketio = SocketIO(app, cors_allowed_origins="*")

# --- CONFIGURATION ---
SERIAL_PORT = 'COM3'  
BAUD_RATE = 9600

# Function to parse raw input
def parse_serial_data(line):
    pattern = re.compile(r"UV: ([\d\.]+) \| Total: ([\d\.]+) \| Heat: ([\d\.]+)")
    match = pattern.search(line)
    if match:
        uv_intensity = float(match.group(1))
        total_dose = float(match.group(2))
        heat_index = float(match.group(3))
        return {
            'uv': uv_intensity,
            'dose': total_dose,
            'heat_index': heat_index
        }
    return None

def read_from_serial():
    try:
        ser = serial.Serial(SERIAL_PORT, BAUD_RATE, timeout=1)
        print(f"Server Running... Reading Nano on {SERIAL_PORT}")
        
        while True:
            if ser.in_waiting > 0:
                line = ser.readline().decode('utf-8').strip()
                parsed_data = parse_serial_data(line)
                
                if parsed_data:
                    # Send structured JSON 
                    socketio.emit('serial_data', parsed_data)
                    
    except Exception as e:
        print(f"Fatal Error: {e}. Is Nano plugged into {SERIAL_PORT}?")

@app.route('/')
def index():
    return render_template('index.html')

if __name__ == '__main__':
    thread = threading.Thread(target=read_from_serial)
    thread.daemon = True
    thread.start()
    
    socketio.run(app, host='0.0.0.0', port=5000, debug=False)