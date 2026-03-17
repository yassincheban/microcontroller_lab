
import os
import paho.mqtt.client as mqtt
from influxdb_client import InfluxDBClient as InfluxDBClient2, Point, WritePrecision
from influxdb_client.client.write_api import SYNCHRONOUS
from datetime import datetime
import threading
import time
import signal
import sys
import json

# ---------------------------------------------------------------
# MQTT SETTINGS
# ---------------------------------------------------------------
MQTT_BROKER = "localhost"           # Address of the MQTT broker
MQTT_PORT = 1883                    # Default MQTT port
MQTT_USER = ""                      # Username (not used here)
MQTT_PASSWORD = ""                  # Password (not used here)
MQTT_TOPICS = [("tempMonitoring", 0)]   # Topics to subscribe to (QoS 0)

# ---------------------------------------------------------------
# INFLUXDB 2.x SETTINGS (from environment)
# ---------------------------------------------------------------
INFLUXDB_URL = os.getenv("INFLUX_URL", "")
INFLUXDB_TOKEN = os.getenv("INFLUX_TOKEN", "")
INFLUXDB_ORG = os.getenv("INFLUX_ORG", "")
INFLUXDB_BUCKET = os.getenv("INFLUX_BUCKET", "")

influx_client = None
write_api = None

def validate_influx_config():
    missing = []
    if not INFLUXDB_URL:
        missing.append("INFLUX_URL")
    if not INFLUXDB_TOKEN:
        missing.append("INFLUX_TOKEN")
    if not INFLUXDB_ORG:
        missing.append("INFLUX_ORG")
    if not INFLUXDB_BUCKET:
        missing.append("INFLUX_BUCKET")
    if missing:
        print("[CONFIG] Missing InfluxDB env vars: " + ", ".join(missing))
        return False
    return True

# ---------------------------------------------------------------
# MQTT CALLBACK: On successful connection
# ---------------------------------------------------------------
def on_connect(client, userdata, flags, rc):
    """
    Called when the client successfully connects to the MQTT broker.
    rc == 0   → connection OK  
    anything else → connection refused
    """
    if rc == 0:
        print(f"[MQTT] Connected OK. Flags: {flags}, userdata: {userdata}")
        # Subscribe only once during the session
        if not getattr(client, "already_subscribed", False):
            client.subscribe(MQTT_TOPICS)
            client.already_subscribed = True
            print(f"[MQTT] Subscribed to: {MQTT_TOPICS}")
    else:
        print(f"[MQTT] Connect failed with rc={rc}")

# ---------------------------------------------------------------
# MQTT CALLBACK: When a message is received
# ---------------------------------------------------------------
def on_message(client, userdata, msg):
    """
    Called every time a subscribed message is received.
    Parses JSON payloads and writes data to InfluxDB.
    """
    try:
        # Decode JSON payload
        data = json.loads(msg.payload.decode('utf-8'))

        # Extract device + simple fields
        device      = data.get("device", "unknown")
        temperature = float(data.get("temperature", 0.0))
        humidity    = float(data.get("humidity", 0.0))
        pressure    = float(data.get("pressure", 0.0))

        # Extract nested accel/gyro data
        accel = data.get("accel", {})
        gyro  = data.get("gyro", {})

        accel_x = float(accel.get("x", 0.0))
        accel_y = float(accel.get("y", 0.0))

        gyro_x = float(gyro.get("x", 0.0))
        gyro_y = float(gyro.get("y", 0.0))
        gyro_z = float(gyro.get("z", 0.0))

        # InfluxDB measurement = MQTT topic
        measurement = msg.topic

        # Build InfluxDB point
        point = (
            Point("deviceMonitoring")    # Measurement name required by task
            .tag("device", device)       # Device Tag
            .field("temperature", temperature)
            .field("humidity", humidity)
            .field("pressure", pressure)
            .field("accel_x", accel_x)
            .field("accel_y", accel_y)
            .field("gyro_x", gyro_x)
            .field("gyro_y", gyro_y)
            .field("gyro_z", gyro_z)
            .time(datetime.utcnow(), WritePrecision.NS)
        )

        # Write to InfluxDB
        write_api.write(bucket=INFLUXDB_BUCKET, org=INFLUXDB_ORG, record=point)

        # Log to console
        print(f"[{datetime.utcnow().isoformat()}] Stored: "
              f"{device} T={temperature} H={humidity} P={pressure} "
              f"AX={accel_x} AY={accel_y} GX={gyro_x} GY={gyro_y} GZ={gyro_z}")

    except Exception as e:
        print(f"[MQTT] Error processing message: {e}")


# ---------------------------------------------------------------
# MAIN APPLICATION LOGIC
# ---------------------------------------------------------------
def main():
    global influx_client, write_api
    if not validate_influx_config():
        print("[CONFIG] InfluxDB not configured. Exiting.")
        return

    # Initialize the InfluxDB client and write interface
    influx_client = InfluxDBClient2(url=INFLUXDB_URL, token=INFLUXDB_TOKEN, org=INFLUXDB_ORG)
    write_api = influx_client.write_api(write_options=SYNCHRONOUS)

    # Create MQTT client instance
    mqtt_client = mqtt.Client(
        client_id="sensor_app",                             # MQTT client ID
        userdata="Hello From IOT Station to the World",     # Optional user data
        clean_session=False  )                              # Persistent session
    # Set username/password if provided
    if MQTT_USER or MQTT_PASSWORD:
        mqtt_client.username_pw_set(MQTT_USER, MQTT_PASSWORD)
    # Register MQTT callback functions
    mqtt_client.on_connect = on_connect
    mqtt_client.on_message = on_message
    # Event used to control clean shutdown
    shutdown_event = threading.Event()
    # Handler for Ctrl+C or system termination
    def handle_sigterm(sig, frame):
        print("\n[SYS] Shutdown signal received. Closing...")
        shutdown_event.set()
    # Register signal handlers
    signal.signal(signal.SIGINT, handle_sigterm)    # Ctrl+C
    signal.signal(signal.SIGTERM, handle_sigterm)   # System kill signal
    # Attempt to connect to the MQTT broker
    try:
        mqtt_client.connect(MQTT_BROKER, MQTT_PORT, 60)
    except Exception as e:
        print(f"[MQTT] Failed to connect: {e}")
        sys.exit(1)
    # Start MQTT networking thread (non-blocking)
    mqtt_client.loop_start()
    print("[SYS] Running without Flask. Press Ctrl+C to stop.")
    try:
        # Main idle loop
        while not shutdown_event.is_set():
            time.sleep(0.5)
    finally:
        # Gracefully shut down MQTT and InfluxDB
        try:
            mqtt_client.loop_stop()
            mqtt_client.disconnect()
        except Exception:
            pass
        try:
            write_api.__del__()          # Close write API
            influx_client.close()        # Close InfluxDB connection
        except Exception:
            pass
        print("[SYS] Clean exit. Bye.")

# ---------------------------------------------------------------
# PROGRAM ENTRY POINT
# ---------------------------------------------------------------
if __name__ == "__main__":
    main()