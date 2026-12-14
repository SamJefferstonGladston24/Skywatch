from flask import Flask, request, jsonify, render_template
from datetime import datetime
from pathlib import Path
import sqlite3

app = Flask(__name__)

# Database location
DATABASE = Path(__file__).with_name("skywatch.db")


# Connect to SQLite
def get_db():
    connection = sqlite3.connect(DATABASE)
    connection.row_factory = sqlite3.Row
    return connection


# Create database and table
def initialize_database():
    with get_db() as connection:
        connection.execute("""
            CREATE TABLE IF NOT EXISTS sensor_readings (
                id INTEGER PRIMARY KEY AUTOINCREMENT,
                temperature REAL NOT NULL,
                humidity REAL NOT NULL,
                timestamp TEXT NOT NULL
            )
        """)

        # Restore the latest sensor reading
        latest = connection.execute("""
            SELECT temperature, humidity, timestamp
            FROM sensor_readings
            ORDER BY id DESC
            LIMIT 1
        """).fetchone()

        if latest:
            sensor_data["temperature"] = latest["temperature"]
            sensor_data["humidity"] = latest["humidity"]
            sensor_data["last_update"] = latest["timestamp"]


# Store latest sensor readings
sensor_data = {
    "temperature": None,
    "humidity": None,
    "last_update": None
}


# Main dashboard route
@app.route("/")
def home():
    return render_template("index.html")


# Receive ESP32 sensor readings
@app.route("/update", methods=["POST"])
def update():

    data = request.get_json(silent=True)

    if not data:
        return jsonify({
            "error": "No JSON data received"
        }), 400

    try:
        temperature = float(data["temperature"])
        humidity = float(data["humidity"])

    except (KeyError, TypeError, ValueError):
        return jsonify({
            "error": "Invalid sensor data"
        }), 400

    if not (
        -40 <= temperature <= 80
        and 0 <= humidity <= 100
    ):
        return jsonify({
            "error": "Sensor values out of range"
        }), 400

    timestamp = datetime.now().astimezone().isoformat()

    # Save readings permanently
    try:
        with get_db() as connection:
            connection.execute("""
                INSERT INTO sensor_readings
                (temperature, humidity, timestamp)
                VALUES (?, ?, ?)
            """, (temperature, humidity, timestamp))

    except sqlite3.Error as error:
        print("Database error:", error)

        return jsonify({
            "error": "Could not save sensor readings"
        }), 500

    # Update latest readings
    sensor_data["temperature"] = temperature
    sensor_data["humidity"] = humidity
    sensor_data["last_update"] = timestamp

    print("New sensor data received:")
    print("Temperature:", temperature, "°C")
    print("Humidity:", humidity, "%")
    print("Saved to SQLite database.")

    return jsonify({
        "status": "success"
    })


# Send latest readings to dashboard
@app.route("/data")
def get_data():
    return jsonify(sensor_data)


# Retrieve the last 24 hours of sensor readings
@app.route("/history")
def get_history():
    with get_db() as connection:
        readings = connection.execute("""
            SELECT temperature, humidity, timestamp
            FROM sensor_readings
            WHERE julianday(timestamp) >=
                  julianday('now', '-24 hours')
            ORDER BY id ASC
        """).fetchall()

    history = [dict(reading) for reading in readings]
    return jsonify(history)

# Start application
if __name__ == "__main__":

    initialize_database()

    print("SkyWatch SQLite database initialized.")

    app.run(
        host="0.0.0.0",
        port=5000,
        debug=False
    )