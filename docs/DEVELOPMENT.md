# Development Guide - R_U_WINNING_SON

This document provides detailed information for developers working on the R_U_WINNING_SON project.

![Application Interface](../assets/application-screenshot.png)

## Architecture Overview

The application follows a layered architecture:

1. **Presentation Layer** (Qt UI)
   - `mainwindow.cpp/h` - Main application window
   - `took.cpp/h` - Notification window
   - UI files (.ui) - Layout definitions

2. **Business Logic Layer**
   - `functions.cpp/h` - Core functionality
   - Timer management
   - List management (JSON operations)

3. **Integration Layer**
   - Platform-specific code (Windows/Linux/macOS)
   - Window detection
   - System time functions

## Class Overview

### MainWindow

The main application window handling:
- UI initialization and layout
- Button connections and signal handling
- Timer management and state
- Animation handling for UI elements

**Key Members:**
- `time` - Current elapsed time in milliseconds
- `play` - Timer running state
- `GameMode` - Current mode (true = game, false = work)
- `Timer` - Time limit in milliseconds
- `TimeSpent` - Time spent in current activity

**Key Methods:**
- `on_pushButton_clicked()` - Start timer
- `on_pushButton_2_clicked()` - Stop timer
- `on_pushButton_3_clicked()` - Update timer (called continuously)
- `on_pushButton_4_clicked()` - Reset timer
- `on_pushButton_5_clicked()` - Toggle game/work mode
- `on_pushButton_6_clicked()` - Toggle tasks display

### Functions

Core functionality class handling:
- Application process detection
- JSON file management
- List operations
- Time calculations

**Key Methods:**

**List Management:**
- `createJsonFile()` - Initialize default.json
- `addElementToList(element, listType)` - Add to list
- `removeElementFromList(element, listType)` - Remove from list
- `getAllElementsInList(listType)` - Get all items
- `checkElementInList(element)` - Check if exists

**Task Management:**
- `createJsonFileT()` - Initialize task.json
- `addElementToListT(element, listType)` - Add task
- `removeElementFromListT(element, listType)` - Remove task
- `getAllElementsInListT(listType)` - Get all tasks
- `checkElementInListT(element)` - Check if task exists

**Time Management:**
- `getCurrentTime()` - Get current steady_clock time_point
- `calculateMillisecondsElapsed(pastTime)` - Calculate elapsed time
- `convertMilliseconds(ms)` - Format as HH:MM:SS.mmm

**Timer Configuration:**
- `initializeTimerFile(initialTimer)` - Create timer_config.json
- `readTimerValue()` - Read timer from file
- `updateTimerValue(newValue)` - Update timer in file

**System Integration:**
- `GetActiveWindowProcess()` - Platform-specific window detection

### Took

Notification window class:
- Displays when time limit is reached
- Plays audio notification
- Stays on top of other windows

## Data Flow

### Application List Management Flow

```
User selects Add App Button
    ↓
Monitor active window until focus returns to main window
    ↓
Get active application name
    ↓
Check if application already exists
    ↓
Add to white_list or black_list in default.json
    ↓
Refresh UI list widget
```

### Task Tracking Flow

```
Timer started → MainWindow::on_pushButton_3_clicked()
    ↓
Check if main window is active
    ↓
Get current time and calculate elapsed milliseconds
    ↓
Get active window process name
    ↓
Check if process is in white list (work mode only)
    ↓
Update elapsed time accordingly
    ↓
Check if time limit reached
    ↓
If exceeded: Show notification window and sound alert
```

## File Operations

All configuration files are JSON format stored in the application's working directory:

### default.json Format
```json
{
  "black_list": ["process1.exe", "process2.exe"],
  "white_list": ["vscode.exe", "notepad.exe"]
}
```

### task.json Format
```json
{
  "work_list": ["Task 1", "Task 2"],
  "game_list": ["Game task 1", "Game task 2"]
}
```

### timer_config.json Format
```json
{
  "timer": 60
}
```

## Platform Specific Code

### Windows (functions.cpp)
```cpp
GetForegroundWindow()          // Get active window
GetWindowThreadProcessId()     // Get process ID
GetWindowText()                // Get window title
```

### Linux (functions.cpp)
```cpp
XOpenDisplay()                 // Connect to X server
DefaultRootWindow()            // Get root window
XGetInputFocus()              // Get focused window
XFetchName()                  // Get window name
```

### macOS (functions.cpp)
```cpp
CGWindowListCopyWindowInfo()   // Get window list
kCGWindowOwnerName             // Get window owner
```

## Key Design Patterns

1. **Singleton Pattern** - Functions class is instantiated per-use
2. **Model-View Pattern** - Qt UI separate from business logic
3. **Observer Pattern** - Qt signals/slots for event handling
4. **Strategy Pattern** - Platform-specific code encapsulation

## Performance Considerations

1. **Timer Updates** - Called every 1ms via QTimer
   - Minimizes CPU usage through efficient elapsed time calculation
   - Uses steady_clock for reliable timing

2. **File I/O** - Performed only when necessary
   - Loads JSON once, modifies in memory
   - Writes only when user makes changes

3. **UI Updates** - Animated transitions with 500ms duration
   - Smooth visual feedback without blocking
   - Asynchronous animation execution

## Memory Management

- Qt handles memory for all QWidget derivatives
- `delete ui` in destructor
- Functions class usually stack-allocated or auto-deleted
- No memory leaks expected with proper Qt patterns

## Building and Debugging

### Build Configuration
- Release builds: `-O2` optimization
- Debug builds: Debug symbols included
- Qt CMake integration handles most configuration

### Debugging Tips
1. Use Qt Creator debugger
2. Enable logging: `QT_LOGGING_RULES=*=true`
3. Check console output for error messages
4. Verify JSON files are valid with `jq` or online validators

## Testing Checklist

- [ ] Timer starts and stops correctly
- [ ] Timer resets to zero
- [ ] Elapsed time displays correctly
- [ ] Game/Work mode toggles properly
- [ ] Applications can be added to lists
- [ ] Applications can be removed from lists
- [ ] Tasks can be added and removed
- [ ] Time limit triggers notification
- [ ] Notification sound plays
- [ ] Configuration persists across sessions
- [ ] Works in all three modes: Work, Game, Paused

## Future Enhancement Ideas

1. **Database Integration** - Replace JSON with SQLite
2. **Statistics** - Track time spent over days/weeks
3. **Reports** - Generate productivity reports
4. **Themes** - Dark/light mode support
5. **Plugins** - Plugin system for extensions
6. **Cloud Sync** - Synchronize settings across devices
7. **Notifications** - System tray integration
8. **Shortcuts** - Global hotkey support

## Troubleshooting Common Issues

### Compilation Errors
- Ensure Qt 6.8.1 is installed
- Check CMake is finding Qt properly
- Verify all dependencies are installed

### Runtime Issues
- Check working directory contains no special characters
- Verify JSON files are valid
- Check file permissions
- Review console output for errors

### Performance Issues
- Check system resource usage
- Reduce animation complexity if needed
- Verify no infinite loops in event handlers

## Contributing Code

See CONTRIBUTING.md for detailed guidelines.

---

Last Updated: January 2026
