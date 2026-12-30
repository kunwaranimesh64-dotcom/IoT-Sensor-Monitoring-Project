# IoT Sensor Monitoring Dashboard

## Overview
An IoT-based sensor monitoring and data visualization system designed to collect, transmit, store and visualize real-time sensor readings using MQTT, Python, PostgreSQL and Grafana.

## Objectives
- Monitor sensor readings in real time.
- Transfer sensor data using MQTT communication.
- Store sensor readings in a PostgreSQL database.
- Visualize sensor data through Grafana dashboards.
- Explore sensor anomaly detection and monitoring.

## Technologies Used
- Python
- MQTT (Mosquitto)
- PostgreSQL
- Grafana
- ESP32 (hardware integration / testing)
- VS Code

 System Architecture
1. Data Source: ESP32 sensors and Python simulation engine generate sensor readings.
2. Communication: MQTT transfers readings through a broker.
3. Processing: Python handles sensor data and database communication.
4. Storage:PostgreSQL stores timestamped sensor readings.
5. Visualization: Grafana displays sensor measurements using charts and dashboards.

 Features
- MQTT-based sensor data communication.
- Timestamped sensor data storage.
- Real-time monitoring dashboards.
- Historical data visualization.
- Multiple sensor monitoring.
- Experimental anomaly simulation.


Learning Outcomes
- Understanding IoT architecture.
- MQTT communication and message handling.
- Python database integration.
- PostgreSQL data management.
- Grafana dashboard development.
- Time-series data visualization.

 Future Improvements
- Connect multiple physical ESP32 sensor nodes.
- Implement automated anomaly detection using machine learning.
- Improve dashboard design and monitoring.

 Project Status
Prototype / Development.

