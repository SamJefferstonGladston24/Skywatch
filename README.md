# SkyWatch
### ESP32-Based Weather Monitoring System

## About the Project

SkyWatch is an IoT-based weather monitoring system built around an ESP32 microcontroller and a DHT22 temperature and humidity sensor.

The project brings together embedded electronics, cloud computing, and web development to create a system that collects environmental data and makes it accessible through a web-based dashboard.

The ESP32 reads temperature and humidity measurements from the DHT22 sensor and displays the readings locally on an OLED screen. At the same time, it sends the collected data over Wi-Fi to a Python Flask application hosted on an Oracle Cloud virtual machine.

On the server, the Flask application receives the incoming measurements, processes them, and stores them in an SQLite database. The dashboard provides a way to view the collected readings and access historical sensor data.

## How the System Works

SkyWatch is made up of three main parts: the hardware, the cloud-based backend, and the web dashboard.

**The hardware**

An ESP32 acts as the main controller, collecting measurements from the DHT22 sensor. An OLED display provides a local view of the temperature and humidity readings. The ESP32 uses a Wi-Fi connection to communicate with the server.

**The backend**

The backend is developed in Python using Flask and runs on Oracle Cloud Infrastructure. It receives sensor measurements through an HTTP endpoint, validates the incoming data, and stores the readings in an SQLite database.

**The web dashboard**

The web interface is built with HTML and is served by the Flask application. It allows the collected sensor information to be viewed through a browser, including historical readings.

## Technologies Used

- ESP32 microcontroller
- DHT22 temperature and humidity sensor
- OLED display
- Arduino framework and C++
- Python
- Flask
- SQLite
- HTML
- Oracle Cloud Infrastructure
- Visual Studio Code
- Git and GitHub

## Project Structure

The repository contains the main application files and the ESP32 sketch:


SkyWatch/
│
├── app.py
├── index.html
├── SkyWatch.ino
│
└── templates/
    └── index.html

- templates/index.html – Contains the HTML template rendered by Flask when displaying the SkyWatch dashboard.
- index.html – The separate HTML file located in the project root.


**Main files**

- app.py – Handles the Flask application, incoming sensor readings, and database operations.
- SkyWatch.ino – Contains the ESP32 program responsible for reading the sensor and transmitting the measurements.
- templates/index.html – The HTML template used by Flask to display the dashboard.
- index.html – The main dashboard file included in the project.

## Server and Data Handling

The Flask application provides several endpoints for communication and data access:

- / – Loads the SkyWatch dashboard.
- /update – Receives temperature and humidity readings from the ESP32.
- /data – Provides access to sensor data.
- /history – Retrieves historical readings from the previous 24 hours.

SQLite is used to store the collected measurements on the server, allowing the system to maintain a record of sensor readings over time.

## Running the Project

To run the backend in a local Python environment, Python and Flask are required.

Clone the repository:

bash
git clone https://github.com/SamJefferstonGladston24/Skywatch.git


Navigate into the project directory:

bash
cd Skywatch


Create and activate a virtual environment:

bash
python3 -m venv venv
source venv/bin/activate


Install Flask:

bash
pip install flask


Start the application:

bash
python app.py


The ESP32 sketch must be configured with the appropriate Wi-Fi credentials and server address before uploading it to the board.

## Development

SkyWatch is an ongoing project developed through practical experimentation with hardware, software, and cloud infrastructure.

The aim is to build a reliable platform for environmental monitoring while continuing to improve the way sensor data is collected, transmitted, stored, and presented.

There is room for further development, including additional sensors, improved data visualisation, and new monitoring features.


**Repository:** https://github.com/SamJefferstonGladston24/Skywatch
