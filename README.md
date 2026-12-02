# ESP32-Based Drone Flight Controller (LiteWing ESP32 Kit)

A custom multirotor drone flight controller built using the **LiteWing ESP32 Kit** and **MPU6050** IMU sensor, programmed in **C++ (Arduino IDE)** over 6 months at **Dnyanvilas College of Engineering (DVCOE), DBATU**.

## System Architecture
`MPU6050 Motion Sensor` ➔ `LiteWing ESP32 Kit` ➔ `ESCs` ➔ `Brushless Motors`

* **`esp32_drone_float.ino`:** Sends 32-bit `float` CRTP commander packets over Wi-Fi UDP (`192.168.43.42:2390`) at 100 Hz.
* **`esp32_drone_int16.ino`:** Sends scaled `int16_t` CRTP commander packets (`100x` angle scaling) for compact 9-byte payloads.
* **Safety Note:** Always remove propellers before flashing firmware or running bench motor tests.

## Future Scope (AI/ML & Autonomous Systems)
* **Vision-Based Navigation & Obstacle Avoidance:** Integrate an ESP32-CAM or companion compute module running lightweight computer vision models (e.g., OpenCV, MobileNet, or YOLO-Nano) for real-time object detection, landing pad tracking, and autonomous path planning.
* **IMU Sensor Data Modeling & Anomaly Detection:** Log 6-axis MPU6050 accelerometer and gyroscope telemetry over UDP to train time-series ML models (LSTM / Isolation Forest) for motor vibration anomaly detection and predictive maintenance.
* **Reinforcement Learning (RL) Attitude Stabilization:** Use flight telemetry data to simulate and fine-tune adaptive PID or RL-based control policies for improved stability under wind disturbances.

## Project Team (DVCOE)
* **Amod Sanjay Rawtoo** (A.I. & M.L.)
* **Chandraharsh Timkikar** (A.I. & M.L.)
* **Varad Khedekar** (E.N.T.C.)
* **Varun Dakh** (C.E.)
* **Laxman Choudhary** (C.E.)

