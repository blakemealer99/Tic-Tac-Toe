# Tic-Tac-Toe

![image 20261226 223123](image_20261226_223123.png)

A two-player Tic-Tac-Toe game developed in C++ using Raylib. This project is part of my independent Software & AI Performance Engineering career roadmap.

## Features

- Local two-player gameplay
- Horizontal, vertical, and diagonal win detection
- Draw detection
- Keyboard-based game reset
- Modular game logic and rendering functions
- Automated assertion-based unit tests
- Real-time FPS and frame time monitoring
- Function execution benchmarking

## Technologies

- C++
- Raylib
- Visual Studio
- Git and GitHub
- C++ Standard Library (chrono, cassert, iostream)

## Controls

- Left mouse button: Place a mark
- R: Reset the game
- Escape: Close the game

## Automated Testing

Nine test scenarios cover win detection, empty and unfinished boards, draws, and resetting completed games. Assertions run in Debug builds.

## Performance Benchmarking

The winner detection benchmark executes three million function calls using early-win, late-win, and draw board configurations. Execution time is measured using std::chrono::steady_clock. Three trials were conducted for each build configuration.

| Metric | Debug x64 | Release x64 |
|---|---:|---:|
| Average execution time | 27.52 ms | 28.99 ms |
| Average time per call | 9.17 ns | 9.66 ns |
| Throughput | 109.00M calls/s | 103.49M calls/s |

The measurements include benchmark loop, indirect function call, and checksum overhead. Release was slightly slower in these trials, but additional testing would be required to establish a reliable performance difference.

## Lessons Learned

- C++ fundamentals and multidimensional arrays
- Modular programming and function parameters
- Pass by reference and const correctness
- Debugging and regression testing
- Automated unit testing
- Performance measurement and analysis
- Version control

## Developer

Blake Mealer | Mealer Interactive