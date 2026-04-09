# Sperm Screensaver

A visually stunning fullscreen animation featuring 200 swimming sperm cells rendered in real-time using **Direct2D** graphics.

## Overview

This is a Windows 11 screensaver application that displays organic, fluid motion of cellular organisms. Each "sperm" cell features:
- A **10-pixel diameter head** that tapers into a fine tail
- **Smooth arc-based movement** with no jarring direction changes
- **Dynamic color gradients** that shift across the visible spectrum
- **Physics-based bouncing** off screen edges

The result is a mesmerizing, biological-inspired visualization that runs at **60 FPS** in fullscreen.

## Features

✨ **Visual Effects**
- 200 individually simulated sperm cells
- Tapered body design (head to tail gradient)
- HSV color spectrum with smooth transitions
- 50-point trail history per worm
- Smooth curved motion paths (arc-based steering)

⚙️ **Performance**
- Real-time Direct2D rendering
- 60 FPS animation target
- Optimized for Windows 11
- Minimal CPU usage

🎮 **Controls**
- **ESC** - Exit
- **Mouse Click** - Exit
- Any **Keyboard Key** - Exit

## Technical Details

### Architecture

**Data Structures:**
```cpp
struct Point {
    float x, y;           // Position
    float vx, vy;         // Velocity
};

struct Worm {
    Point trail[50];      // 50-segment trail history
    float hue;            // Color (0-360 degrees)
    float speed;          // Movement speed (2-5 px/frame)
    float currentAngle;   // Direction (0-360 degrees)
    float angularVelocity; // Curve rate (-2.5 to 2.5°/frame)
    int framesUntilNewArc; // Frames before picking new curve
};
```

**Movement System:**
- Each worm moves along smooth arcs instead of straight lines
- Every 1-3 seconds, each worm picks a new arc radius
- Physics: bouncing off walls by reflecting the angle
- Trails fade naturally as they age

### Technologies

- **C++** - Core implementation
- **Direct2D** - Graphics rendering
- **Windows API** - Window management and input handling
- **Visual Studio 2022** - Build environment

### Color Rendering

Colors are generated using **HSV to RGB conversion** with:
- Unique hue per worm (spread across 0-360°)
- Hue shifts along the trail for gradient effect
- Alpha blending for trail fade-out effect

## Installation & Running

### Requirements
- **Windows 11** (or Windows 10 with Direct2D support)
- Modern graphics card with Direct2D support
- ~2-3 MB disk space

### Quick Start

1. **Download** `Project1.exe` from the [Releases](https://github.com/mikeoverbay/sperm-screensaver/releases) page
2. **Double-click** the executable to run
3. **Exit** by pressing ESC, clicking, or pressing any key

### Running from Command Line

```bash
C:\path\to\Project1.exe
```

The application will:
- Launch in fullscreen mode
- Display 200 animated sperm cells
- Run at 60 FPS
- Fill your entire primary monitor

## About the Source Code

This repository contains the **compiled executable** (`Project1.exe`) as the primary distribution.

**Source files** (for developers interested in building/modifying):
- `main.cpp` - Core implementation (200 worms, rendering, physics)
- `Header.h` - Data structures (Point, Worm) and function declarations
- `Project1.vcxproj` - Visual Studio 2022 project configuration
- `Cluster.sln` - Solution file

**Note:** To build from source, you'll need Visual Studio 2022 and the Windows 10+ SDK installed.

## Performance Metrics

| Metric | Value |
|--------|-------|
| Target FPS | 60 |
| Number of Worms | 200 |
| Trail Length | 50 points each |
| Total Points Rendered | 10,000 per frame |
| Head Diameter | 10 pixels |
| Memory Usage | ~2-3 MB |

## Customization (For Developers)

To customize the animation, modify constants in `main.cpp` and rebuild:

```cpp
const int NUM_WORMS = 200;      // Number of sperm cells
const int TRAIL_LENGTH = 50;    // Points per trail

// In InitializeWorms():
float speed = 2.0f + (rand() % 30) / 10.0f;  // Speed range (2-5 px/frame)
```

Then rebuild in Visual Studio (Ctrl+Shift+B) with Release | x64 configuration.

## Known Limitations

- Windows 11 only (may work on Windows 10)
- Requires Direct2D support (modern GPUs only)
- No audio component
- Single-monitor support (fullscreen on primary display)

## Future Enhancements

- [ ] Multiple swimming behaviors
- [ ] Interactive controls during playback
- [ ] Customizable speed and density
- [ ] Settings dialog
- [ ] Multi-monitor support
- [ ] Particle effects (bubbles, currents)
- [ ] Sound effects

## Author

**Mike Overbay**

## License

MIT License - Feel free to use, modify, and distribute

## Credits

- Direct2D documentation: Microsoft Docs
- Color space conversions: HSV→RGB algorithms
- Physics: Simple 2D kinematics and collision detection

---

**Enjoy the mesmerizing motion of 200 swimming sperm cells! 🧬**