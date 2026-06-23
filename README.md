# Car Dodging Game

A simple 2D Car Dodging Game developed in C++ using the SFML library. The player controls a car and must avoid incoming enemy vehicles while the game speed gradually increases, making the gameplay more challenging over time.

## Features

* Smooth left and right player movement
* Randomly generated enemy vehicles
* Collision detection and game over system
* Dynamic score tracking
* Increasing difficulty based on score
* Animated road divider effect
* Sound effects for car start, running engine, and crashes
* Pause and resume functionality
* Menu and game over screens

## Technologies Used

* C++
* SFML Graphics
* SFML Audio

## Controls

| Key         | Action                 |
| ----------- | ---------------------- |
| Left Arrow  | Move Left              |
| Right Arrow | Move Right             |
| Enter       | Start / Pause / Resume |
| Esc         | Exit Game              |

## Project Structure

Assets/

* WhiteCar.png
* RedCar1.png
* RedCar2.png
* YellowCar1.png
* YellowCar2.png
* YellowCar3.png
* car_start.wav
* car_run.wav
* car_crash.wav
* KOMIKAP_.ttf

Source Files:

* main.cpp

## Gameplay

The objective is to dodge incoming vehicles for as long as possible. Each enemy car successfully avoided increases the score. Every 20 points, the game speed increases, making the game progressively harder.

## Learning Outcomes

* Object-Oriented Programming in C++
* Game loop implementation
* Event handling in SFML
* Collision detection
* Audio integration
* Real-time rendering and animation
* State management (Menu, Playing, Paused, Game Over)

## Future Improvements

* Multiple levels
* High score saving system
* Different road environments
* Power-ups and boosts
* Background music
* Mobile support

## Author

Mousumi Panda
B.Tech CSE Student
