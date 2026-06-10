# Face Recognition Door Access System

## Description

This project is composed of two separate repositories:

* **Python Repository**: Handles face detection and face recognition using OpenCV and the face_recognition library.
* **Arduino Repository**: Simulates a door access controller using Arduino C++ and PlatformIO.

When an authorized face is recognized, the Python application sends a command through serial communication to the Arduino system, which opens the door.

## Technologies

### Python Repository

* Python
* OpenCV
* face_recognition
* NumPy

### Arduino Repository

* Arduino C++
* PlatformIO

## Features

* Real-time face detection
* Face recognition of authorized users
* Door opening simulation
* Access denied for unknown users

## Repositories

### Python Application

Responsible for:

* Capturing camera frames
* Detecting and recognizing faces
* Sending access commands to Arduino

### Arduino Application

Responsible for:

* Simulating door opening
* Managing access status

## Workflow

1. Camera captures a face.
2. Python recognizes the user.
3. Python sends an access command via serial communication.
4. Arduino receives the command.
5. The door opens if access is granted.

