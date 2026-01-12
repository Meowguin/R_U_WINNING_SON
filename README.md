# R_U_WINNING_SON

A Qt-based time management and task tracking application for monitoring work and game application usage with customizable whitelists and blacklists.

![Application Screenshot](assets/application-screenshot.png)

## Table of Contents

- [Features](#features)
- [Requirements](#requirements)
- [Project Structure](#project-structure)
- [Building](#building)
- [Usage](#usage)
- [Configuration](#configuration)
- [File Structure](#file-structure)
- [License](#license)

## Features

- **Time Tracking**: Monitor elapsed time for work and gaming sessions
- **Application Management**: Create and manage white/black lists of applications
- **Task Management**: Organize work and gaming tasks
- **Timer Configuration**: Set custom time limits for sessions
- **Cross-Platform Support**: Works on Windows, Linux, and macOS
- **JSON Configuration Files**: Easy-to-edit configuration and task lists
- **GUI Interface**: User-friendly Qt-based interface
- **Audio Notifications**: Get notified when sessions end

## Requirements

### Dependencies

- **Qt 6.8.1** or higher
- **C++17** or higher
- **CMake 3.23** or higher
- **nlohmann/json** library (included in project)

### Platform Specific

- **Windows**: MinGW 64-bit or MSVC compiler
- **Linux**: GCC or Clang compiler with X11 development libraries
- **macOS**: Xcode with ApplicationServices framework

## Project Structure

```
R_U_WINNING_SON/
├── src/                        # Source files (.cpp)
│   ├── main.cpp
│   ├── mainwindow.cpp
│   ├── functions.cpp
│   └── took.cpp
├── include/                    # Header files (.h)
│   ├── mainwindow.h
│   ├── functions.h
│   ├── took.h
│   └── json.hpp
├── ui/                         # Qt Designer UI files
│   ├── mainwindow.ui
│   └── took.ui
├── resources/                  # Resources and configuration
│   └── resourse.qrc
├── assets/                     # Images and screenshots
│   └── application-screenshot.png
├── docs/                       # Documentation
│   ├── INSTALLATION.md
│   └── DEVELOPMENT.md
├── CMakeLists.txt              # CMake build configuration
├── README.md                   # This file
├── LICENSE                     # MIT License
└── .gitignore                  # Git ignore rules
```

## Building

### Using Qt Creator

1. Open the project in Qt Creator
2. Configure CMake with Qt 6.8.1 MinGW 64-bit
3. Click "Build" → "Build All"
4. Run the application

### Using CMake from Command Line

```bash
# Create build directory
mkdir build
cd build

# Generate build files (Linux/macOS)
cmake ..

# Generate build files (Windows with MinGW)
cmake .. -G "Unix Makefiles"

# Build the project
cmake --build .

# Run the application
./R_U_WINNING_SON
```

### Using Qt with qmake (if applicable)

```bash
qmake
make
./R_U_WINNING_SON
```

## Usage

### Launching the Application

1. Start the application by running the executable
2. The main window will display:
   - A timer showing elapsed time
   - Control buttons (Start, Stop, Reset)
   - Mode toggle (Work/Game)
   - Tasks display
   - Application list management

### Main Features

#### Timer Control

- **Start Button**: Begin tracking time
- **Stop Button**: Pause the timer
- **Reset Button**: Clear the timer
- **Change Time Button**: Set custom time limits (in minutes)

#### Application Management

- **Work Apps List**: Applications allowed during work sessions
- **Game Apps List**: Applications allowed during gaming sessions
- Add new applications by clicking the active window when prompted
- Remove applications by selecting and deleting them

#### Task Management

- **Add Tasks**: Create tasks for work or gaming modes
- **View Tasks**: See all tasks in the current mode
- **Delete Tasks**: Remove completed or unnecessary tasks

#### Game/Work Mode

- Toggle between gaming and work modes
- Different task lists and application restrictions for each mode
- Time tracking adjusts based on the active application list

## Configuration

### Configuration Files

The application creates and manages three JSON configuration files:

#### `default.json`

Manages application white/black lists:

```json
{
  "black_list": ["discord.exe", "chrome.exe"],
  "white_list": ["vscode.exe", "notepad.exe"]
}
```

#### `task.json`

Stores work and gaming tasks:

```json
{
  "work_list": ["Complete project", "Write documentation"],
  "game_list": ["Finish level 5", "Unlock achievement"]
}
```

#### `timer_config.json`

Stores timer settings:

```json
{
  "timer": 60
}
```

### How to Configure

1. Modify JSON files directly in the application's working directory
2. Or use the GUI to add/remove applications and tasks
3. Changes are automatically saved to JSON files

## File Structure Details

### Core Components

**main.cpp**
- Application entry point
- Initializes QApplication
- Sets window icon and title

**mainwindow.h / mainwindow.cpp**
- Main application window
- UI layout and organization
- Event handlers for buttons and controls
- Timer and state management

**functions.h / functions.cpp**
- Core business logic
- JSON file management
- Application process detection (Windows/Linux/macOS)
- Time calculation utilities
- List management functions

**took.h / took.cpp**
- Notification window implementation
- Displays when time limit is reached
- Audio notification playback

### Resources

**mainwindow.ui / took.ui**
- Qt Designer UI definitions
- Layout specifications
- Widget properties

**resourse.qrc**
- Application resources (icons, images)

**json.hpp**
- Single-header JSON library
- Full JSON support without external dependencies

## Key Functions

### List Management

- `createJsonFile()` - Initialize application lists
- `addElementToList(element, listType)` - Add application to list
- `removeElementFromList(element, listType)` - Remove application
- `getAllElementsInList(listType)` - Retrieve all applications
- `checkElementInList(element)` - Check if application exists

### Task Management

- `createJsonFileT()` - Initialize task lists
- `addElementToListT(element, listType)` - Add task
- `removeElementFromListT(element, listType)` - Remove task
- `getAllElementsInListT(listType)` - Retrieve all tasks
- `checkElementInListT(element)` - Check if task exists

### Timing

- `getCurrentTime()` - Get current system time
- `calculateMillisecondsElapsed(pastTime)` - Calculate elapsed time
- `convertMilliseconds(ms)` - Format milliseconds as HH:MM:SS.mmm
- `readTimerValue()` - Get configured timer value
- `updateTimerValue(newValue)` - Update timer setting

### System Integration

- `GetActiveWindowProcess()` - Get active window title (platform-specific)
  - Windows: Uses GetForegroundWindow API
  - Linux: Uses X11 XGetInputFocus
  - macOS: Uses ApplicationServices framework

## Troubleshooting

### Application Won't Start

- Ensure Qt 6.8.1 is properly installed
- Check that all dependencies are available
- Verify MinGW is in your PATH

### Timer Not Working

- Ensure configuration files are created in the application directory
- Check file permissions
- Verify JSON files are properly formatted

### Audio Not Playing

- Ensure "Stook.mp3" is in the same directory as the executable
- Check audio device configuration

### Active Window Detection Not Working

- **Windows**: Requires admin privileges for some applications
- **Linux**: Requires X11 (not compatible with Wayland)
- **macOS**: Requires accessibility permissions

## License

[Specify your license here - MIT, GPL, etc.]

## Author

Developed for personal time management and task tracking.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or report issues.

## Support

For issues, feature requests, or questions, please open an issue in the repository.

---

**Last Updated**: January 2026
