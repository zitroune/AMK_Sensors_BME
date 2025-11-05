import paho.mqtt.client as mqtt
import csv
import os
import json
from datetime import datetime

BROKER = "172.27.34.165"
PORT = 1884
TOPIC = "bme"
LOGFILE = "mqtt_log.csv"

# --- CSV-Setup ---
FIELDNAMES = ["timestamp", "temperature", "humidity", "pressure", "resistance"]

# Create file with header if it doesn’t exist yet
if not os.path.exists(LOGFILE):
    with open(LOGFILE, "w", newline="") as f:
        writer = csv.writer(f)
        writer.writerow(FIELDNAMES)

# --- MQTT Callback ---
def on_message(client, userdata, msg):
    payload = msg.payload.decode().strip()
    timestamp = datetime.now().isoformat(sep=" ", timespec="seconds")

    # Try to parse JSON (falls du später JSON sendest)
    try:
        data = json.loads(payload)
        row = [
            timestamp,
            data.get("temperature", ""),
            data.get("humidity", ""),
            data.get("pressure", ""),
            data.get("resistance", "")
        ]
    except json.JSONDecodeError:
        # Fallback: CSV-ähnlicher Text (z. B. "23.4,45.2,1013.2,1.2,200")
        row = [timestamp] + payload.split(",")

    with open(LOGFILE, "a", newline="") as f:
        csv.writer(f).writerow(row)

    print(f"{timestamp} - {payload}")

# --- Reconnect Handler ---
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
client.loop_forever()