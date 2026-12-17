# Drayb n' Arayb

**DRAYB N' ARAYB: An IoT Real-Time Parking Management System Using Dijkstra's Algorithm for Divine Word College of Legazpi**

A thesis prototype that shows parking slot availability in real time and models shortest-path routing to parking areas using Dijkstra's algorithm.

- **Author:** Rey Gabriel L. Literal
- **Degree:** BS Computer Science, Divine Word College of Legazpi (DWCL)
- **Adviser:** Reilan L. Cadubla
- **Final defense:** September 12, 2024 (Passed)
- **Submitted:** December 2024

## Demo

<video src="docs/arayb-preview.mp4" controls width="900"></video>

> Full demo video: `Arayb.mp4` (upload as a GitHub Release asset for the original full-quality file).

## The Problem

DWCL's campus parking ran on a first-come, first-served basis. Drivers queued at the gate while guards checked car passes and then relied on radio calls to find out whether the lot had space. If it was full, students were turned away and often ended up parking on the street behind the school, where they were worried about scratches and accidents.

Interviews with 15 students and 4 school personnel showed the same pattern: wasted time queuing with no information, an unreliable radio-based process, and some concern about unequal access to spaces.

## What Was Built

A prototype that shows which parking slots are free in real time.

- **Sensing:** Infrared sensors at each slot, read by a microcontroller (Arduino/ESP32), detect whether a slot is occupied.
- **Backend:** The microcontroller sends slot status to a Node-RED server.
- **User side:** A Node-RED dashboard, viewable on a phone through the Remote-RED app, shows each slot as Available or Occupied. The prototype dashboard has a 12-slot lot.
- **Routing:** Dijkstra's algorithm finds the shortest path to the parking area on a weighted graph. The design adjusts edge weights using both distance and parking availability.

```text
IR sensors -> Microcontroller -> Node-RED -> Phone dashboard
                                    |
                           Dijkstra routing (graph of campus paths)
```

## Firmware (This Repository)

This repo includes the Arduino sensing sketch used by the prototype: [`firmware/IrSensor/IrSensor.ino`](firmware/IrSensor/IrSensor.ino).

What the sketch does:
- Monitors **12 IR sensors** on digital pins `2`–`13`.
- Uses `INPUT_PULLUP` and treats sensors as **active-LOW** (state is inverted in code).
- Reads sensors every **50 ms**.
- When a sensor is triggered, prints a comma-separated slot state line to Serial at **9600 baud**.

Example serial output:

```text
 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
```

### Running the firmware

1. Open `firmware/IrSensor/IrSensor.ino` in the Arduino IDE.
2. Select your board (Arduino/ESP32-compatible) and port.
3. Upload the sketch.
4. Open Serial Monitor at **9600** baud to view slot states.

## Method

The project used Rapid Application Development (RAD): requirements planning, design (prototype and feedback from adviser), construction, and deployment/testing. Data came from interviews, an online survey (Google Forms), and on-site observation of how guards handled the lot.

**Respondents:** 44 total (19 interviewed, 25 surveyed).

## Results

The system was evaluated with the ISO 25010 software quality model on a 5-point scale. Both groups rated it "More Than What Is Expected."

| Characteristic    | IT experts (n=3) | End users (n=5) |
| ----------------- | ---------------: | --------------: |
| Compatibility     |             4.00 |            3.70 |
| Reliability       |             3.67 |            4.40 |
| Usability         |             3.87 |            4.53 |
| Maintainability   |             3.73 |            4.00 |
| **Overall**       |         **3.82** |        **4.16** |

In the interviews and survey, most respondents agreed that finding a parking space is time-consuming (86.7% of interviewees; 100% of survey respondents who gave an opinion).

## Limitations

- **Small sample:** The evaluation involved 3 IT experts and 5 users, so the scores show promise but don't prove effectiveness at scale.
- **Prototype scope:** It covered one small lot with a limited number of slots, not the whole campus.
- **Not included:** Payment, billing, and reservation/booking features were deliberately left out to keep the core system working.
- **Navigation:** The thesis describes in-app route guidance. The working prototype is the real-time availability dashboard, with Dijkstra's algorithm for routing.
- **Pathfinding model:** Dijkstra's algorithm finds shortest paths on a graph with fixed weights.

## Recommendations (from the thesis)

- Add a camera for visual feedback and a small display on the device.
- Add video streaming, traffic monitoring, and compatibility with other campus systems.
- Explore machine learning for prediction, push notifications, and a better web interface.
- Extend the study beyond the DWCL campus.

## Tech Stack

- C++ (Arduino IDE)
- JavaScript
- Node-RED
- Remote-RED mobile app
- Infrared sensors
- ESP32 (or equivalent microcontroller)
- Google Forms
