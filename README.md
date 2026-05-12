# Rush Hour Game (C++ Version)

A 2D Rush Hour taxi simulation game built with C++ and OpenGL/GLUT. Navigate through city traffic, pick up passengers, and complete delivery missions in this classic urban taxi driving experience!

**Author: M.Sameer Saadi**

## Overview

This is the C++ implementation of the Rush Hour taxi game where players take on the role of a taxi driver in a busy city. The game features two distinct modes - Taxi Mode for passenger pickup and delivery, and Delivery Mode for cargo transport.

## Features

- 🏁 **Multiple Game Modes**: Career, Time Challenge, and Free Play modes
- 🎮 **Smooth Controls**: Arrow key navigation with responsive movement
- 🚗 **Vehicle Physics**: Realistic car movement and collision detection
- ⏱️ **Time Management**: Race against the clock in time-limited challenges
- 🏆 **Scoring System**: Earn points for successful missions and good driving
- 🎨 **Colorful Graphics**: OpenGL-based 2D graphics with visual effects
- 🎵 **Sound Support**: Background music and sound effects (optional)
- 💾 **Save System**: Save your progress and high scores

## Game Mechanics

### Objective
Navigate your car through city traffic to reach destinations while avoiding obstacles and completing missions within the time limit.

### Controls
- **Arrow Keys**: Move car (Up, Down, Left, Right)
- **Spacebar**: Action/Pick up items
- **M**: Return to main menu
- **ESC**: Exit game

### Game Elements
- **Player Car**: Red vehicle controlled by the player
- **Traffic**: Moving vehicles to avoid
- **Obstacles**: Barriers and hazards on the road
- **Pickups**: Items to collect for bonus points
- **Fuel System**: Manage fuel consumption during gameplay

## Installation & Setup

### Prerequisites

#### Windows
- Visual Studio or MinGW compiler
- OpenGL libraries
- GLUT library
- FreeImage library
- CImg library

#### Linux
- GCC compiler
- OpenGL development libraries
- GLUT development libraries
- FreeImage development library
- CImg library

### Quick Setup (Linux)
```bash
# Install required libraries
chmod +x install-libraries.sh
./install-libraries.sh

# Compile the game
make

# Run the game
./game
```

### Manual Compilation

#### Windows (Visual Studio)
1. Create a new C++ project
2. Add source files (`game.cpp`, `util.cpp`)
3. Link against OpenGL, GLUT, and FreeImage libraries
4. Build and run

#### Linux/Unix
```bash
# Compile manually
g++ -o game game.cpp util.cpp -lglut -lGLU -lGL -lfreeimage -lX11 -pthread

# Run the game
./game
```

## Project Structure

```
car-racing-game/
├── README.md              # This documentation file
├── Makefile              # Build configuration
├── game.cpp              # Main game logic and implementation
├── util.cpp              # Utility functions and graphics helpers
├── util.h                # Header file with declarations and constants
├── CImg.h                # CImg library for image processing
└── install-libraries.sh  # Automated library installer (Linux)
```

## Technical Details

### Architecture
- **Graphics**: OpenGL 2D rendering with GLUT
- **Language**: C++ with standard library features
- **Build System**: Makefile for cross-platform compilation
- **Image Processing**: CImg library for graphics operations

### Key Components

#### Game Loop
- Main game loop running at 80 FPS
- Real-time input handling and collision detection
- Smooth animation and movement system

#### Graphics System
- OpenGL-based 2D rendering
- Custom drawing functions for game elements
- Color management and visual effects

#### Input Handling
- Keyboard input processing for player controls
- Non-printable key handling (arrow keys)
- Printable key handling (spacebar, menu keys)

#### Game States
- Main menu state
- Active gameplay state
- Win/lose screen states
- Pause functionality

### Code Organization

#### Main Classes/Functions
- `DrawMainMenu()`: Renders the main menu interface
- `DrawWinScreen()`: Displays victory screen
- `DrawLooserScreen()`: Shows game over screen
- `NonPrintableKeys()`: Handles arrow key inputs
- `PrintableKeys()`: Handles keyboard inputs
- Game logic functions for movement, collision, scoring

#### Global Variables
- Player position tracking (`xI`, `yI`)
- Game state management (`gameOver`, `Score`)
- Timer system (`minutes`, `seconds`)
- Mission tracking (`role`, `prevjob`)

## Game Modes

### 1. Career Mode
- Complete specific missions and objectives
- Progressive difficulty levels
- Story-based gameplay

### 2. Time Challenge
- Race against the clock to achieve high scores
- Limited fuel adds strategic element
- Best for competitive play

### 3. Free Play
- Practice mode with no time limits
- Explore the game mechanics
- Casual gameplay experience

## Troubleshooting

### Common Issues

1. **Compilation Errors**
   - Ensure all required libraries are installed
   - Check that OpenGL and GLUT are properly configured
   - Verify CImg library is accessible

2. **Graphics Issues**
   - Update graphics drivers
   - Check OpenGL compatibility
   - Ensure display supports required resolution

3. **Runtime Errors**
   - Verify all game assets are present
   - Check file permissions
   - Ensure sufficient system resources

4. **Linux-Specific Issues**
   - Run `install-libraries.sh` to install dependencies
   - Check library paths in Makefile
   - Verify X11 display is properly configured

### Performance Optimization
- Adjust FPS setting in `util.h` if experiencing lag
- Disable background music if performance is poor
- Reduce graphics quality if needed

## Development Notes

### Adding New Features
- Extend game modes in main game loop
- Add new game elements in drawing functions
- Implement scoring variations in game logic

### Customization
- Modify colors and visual elements in `util.h`
- Adjust game parameters and difficulty settings
- Add new levels or obstacles

### Cross-Platform Considerations
- Platform-specific OpenGL includes are commented in `util.h`
- Makefile can be modified for different compilers
- Library paths may need adjustment for different systems

## Contributing

1. Fork the repository
2. Create a feature branch
3. Implement your changes
4. Test thoroughly on multiple platforms
5. Submit a pull request

## License

This project is provided for educational purposes. Feel free to modify and distribute while maintaining proper attribution to the original author.

## Acknowledgments

- **Author**: Dr. Sibt Ul Hussain
- **Graphics**: OpenGL and GLUT libraries
- **Image Processing**: CImg library by David Tschumperlé
- **Build System**: GNU Make
- **Testing**: Various contributors and testers

---

**Note**: This game serves as an excellent example of 2D game development in C++, demonstrating OpenGL graphics, real-time input handling, and game state management in a structured, educational codebase.
