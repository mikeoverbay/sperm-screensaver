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

## Building

### Requirements
- Windows 11
- Visual Studio 2022 (Community Edition or higher)
- Windows 10+ SDK

### Build Steps

1. Clone the repository:
   ```bash
   git clone https://github.com/mikeoverbay/sperm-screensaver.git
   ```

2. Open in Visual Studio:
   ```
   C:\path\to\sperm-screensaver\Cluster.sln
   ```

3. Select **Release | x64** configuration

4. Build:
   ```
   Ctrl+Shift+B
   ```

5. Output:
   ```
   C:\path\to\sperm-screensaver\x64\Release\Project1.exe
   ```

## Running

**As a Standalone App:**
```bash
C:\path\to\Project1.exe
```

**Fullscreen Screensaver:**
- Double-click the executable
- Fills entire screen
- Exit with ESC, click, or any key

## File Structure

```
sperm-screensaver/
├── main.cpp              # Core implementation
├── Header.h              # Data structures & declarations
├── Project1.vcxproj      # Visual Studio project
├── Cluster.sln           # Solution file
└── README.md             # This file
```

## Performance Metrics

| Metric | Value |
|--------|-------|
| Target FPS | 60 |
| Number of Worms | 200 |
| Trail Length | 50 points each |
| Total Points Rendered | 10,000 per frame |
| Head Diameter | 10 pixels |
| Memory Usage | ~2-3 MB |

## Customization

You can easily customize the screensaver by modifying constants in `main.cpp`:

```cpp
const int NUM_WORMS = 200;      // Number of sperm cells
const int TRAIL_LENGTH = 50;    // Points per trail

// In InitializeWorms():
float speed = 2.0f + (rand() % 30) / 10.0f;  // Speed range
```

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