import paho.mqtt.client as mqtt
import csv
import time
from datetime import datetime
from pathlib import Path

# --- MQTT Configuration ---
BROKER = "172.27.34.165"
PORT = 1884
TOPIC = "bme"

# --- File & Directory Setup ---
SCRIPT_DIR = Path(__file__).resolve().parent
DATA_DIR = SCRIPT_DIR.parents[1] / "data" / "collect"
DATA_DIR.mkdir(parents=True, exist_ok=True)

FIELDNAMES = ["timestamp", "temperature", "humidity", "pressure", "resistance"]

# --- Global State ---
current_file = None
measurement_id = 0


def create_new_logfile():
    """Creates a new CSV logfile with incremented measurement ID."""
    global measurement_id, current_file

    measurement_id += 1
    date_str = datetime.now().strftime("%Y-%m-%d")
    filename = f"{date_str}_measurement_{measurement_id:02d}.csv"
    filepath = DATA_DIR / filename

    with open(filepath, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(FIELDNAMES)

    current_file = filepath
    print(f"[INFO] Created new log file: {current_file}")


def append_to_log(payload: str):
    """Appends a line of sensor data to the current logfile."""
    global current_file

    if current_file is None:
        print("[WARN] No active logfile. Ignoring data until START received.")
        return

    timestamp = datetime.now().isoformat(sep=" ", timespec="seconds")
    values = payload.split(",")
    row = [timestamp] + values

    with open(current_file, "a", newline="") as f:
        csv.writer(f).writerow(row)

    print(f"{timestamp} - {payload}")


# --- MQTT Callbacks ---
def on_message(client, userdata, msg):
    payload = msg.payload.decode().strip()

    if payload.upper() == "START":
        create_new_logfile()
    else:
        append_to_log(payload)


def on_disconnect(client, userdata, rc):
    print("[WARN] MQTT disconnected. Reconnecting...")
    while True:
        try:
            client.reconnect()
            print("[INFO] Reconnected to broker.")
            break
        except:
            print("[INFO] Retry in 5 seconds...")
            time.sleep(5)


# --- MQTT Setup ---
client = mqtt.Client()
client.on_message = on_message
client.on_disconnect = on_disconnect

client.connect(BROKER, PORT, 60)
client.subscribe(TOPIC)

print(f"[INFO] Listening on {BROKER}:{PORT}, topic '{TOPIC}'")
print("[INFO] Waiting for 'START' signal to begin logging...")

client.loop_forever()