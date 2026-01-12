# Installation Guide - R_U_WINNING_SON

This guide provides step-by-step instructions for installing and setting up R_U_WINNING_SON.

![Application Interface](../assets/application-screenshot.png)

## Table of Contents

- [System Requirements](#system-requirements)
- [Installation Steps](#installation-steps)
- [Post-Installation](#post-installation)
- [Platform-Specific Instructions](#platform-specific-instructions)
- [Troubleshooting](#troubleshooting)

## System Requirements

### Minimum Requirements

- **RAM**: 512 MB
- **Disk Space**: 200 MB (including Qt libraries)
- **Screen Resolution**: 1024x768 minimum

### Recommended Requirements

- **RAM**: 2 GB
- **Disk Space**: 1 GB
- **Screen Resolution**: 1920x1080

## Installation Steps

### 1. Install Qt Framework

#### Windows
1. Download Qt Online Installer from https://www.qt.io/download
2. Run the installer
3. Sign in with Qt account (or create free one)
4. Select Custom Installation
5. Choose Qt 6.8.1
6. Select components:
   - Qt 6.8.1 → MinGW 11.2.0 64-bit OR MSVC 2022 64-bit
   - Developer and Designer Tools → CMake
   - Developer and Designer Tools → Ninja
7. Complete installation (usually installs to C:\Qt)

#### Linux (Ubuntu/Debian)
```bash
sudo apt-get update
sudo apt-get install qt6-base-dev qt6-multimedia-dev cmake g++
```

#### Linux (Fedora/RHEL)
```bash
sudo dnf install qt6-qtbase-devel qt6-qtmultimedia-devel cmake gcc-c++
```

#### macOS
```bash
brew install qt@6 cmake
```

### 2. Install CMake

#### Windows
- Already included in Qt installation via Qt Online Installer
- Or download from: https://cmake.org/download

#### Linux
```bash
sudo apt-get install cmake        # Ubuntu/Debian
sudo dnf install cmake            # Fedora/RHEL
```

#### macOS
```bash
brew install cmake
```

### 3. Clone the Repository

```bash
git clone https://github.com/yourusername/R_U_WINNING_SON.git
cd R_U_WINNING_SON
```

### 4. Build the Project

#### Using Qt Creator (Easiest)

1. Open Qt Creator
2. File → Open File or Project
3. Navigate to CMakeLists.txt in the project folder
4. Click Open
5. Configure the project:
   - Select Qt 6.8.1 kit
   - Select appropriate compiler (MinGW/MSVC for Windows, GCC for Linux)
6. Click "Configure Project"
7. Build → Build All (or press Ctrl+B)
8. Project → Run (or press Ctrl+R)

#### Using Command Line

```bash
# Create build directory
mkdir build
cd build

# Run CMake
cmake ..

# Build
cmake --build .

# Run application
./R_U_WINNING_SON     # Linux/macOS
R_U_WINNING_SON.exe   # Windows
```

## Post-Installation

### 1. Prepare Application Resources

The application needs the following files in its working directory:

- **Icon.ico** - Application window icon
- **Stook.mp3** - Notification sound (optional)
- **Default JSON files** will be created automatically on first run

### 2. Initial Configuration

On first launch:
1. Application creates `default.json` with empty lists
2. Application creates `task.json` with empty task lists
3. Application creates `timer_config.json` with default timer value

### 3. Add Applications to Lists

1. Click "EditAppsLists" button
2. Click "Add" under "WorkApps List" or "GameApps List"
3. Switch to the application you want to add
4. Click back in the timer window - application is added
5. Repeat for other applications

### 4. Create Tasks

1. Click "Tasks" button
2. Type task description in the text field
3. Click "Add" button
4. Task appears in the tasks list
5. Remove completed tasks by selecting and clicking "Del"

### 5. Set Timer

1. Click "Timer" button
2. Enter desired time limit in minutes
3. Click "Change time" button
4. Click "off" to toggle task visibility

## Platform-Specific Instructions

### Windows

#### Setup Path (If using command line)

Add Qt to PATH:
```bash
# Add to System Environment Variables
C:\Qt\6.8.1\mingw_64\bin
C:\Qt\Tools\CMake\bin
C:\Qt\Tools\mingw1120_64\bin
```

#### Firewall
Application may request network access for:
- X11 or system integration (deny is safe)
- Accept if you want network features

#### Anti-virus
Disable real-time scanning temporarily during build for faster compilation.

### Linux

#### X11 Requirement
Linux builds require X11 (not compatible with Wayland).

Check your display server:
```bash
echo $XDG_SESSION_TYPE
```

If it shows "wayland", switch to X11 in login screen.

#### Additional Libraries
Some systems may need additional packages:
```bash
sudo apt-get install libx11-dev libxfixes-dev    # Ubuntu/Debian
sudo dnf install libX11-devel libXfixes-devel    # Fedora/RHEL
```

#### Permission Issues
If application can't detect windows, run with:
```bash
./R_U_WINNING_SON &
```

### macOS

#### Code Signing
If you get signature errors:
```bash
codesign -s - ./R_U_WINNING_SON
```

#### Accessibility
Grant accessibility permissions:
1. System Preferences → Security & Privacy → Accessibility
2. Add R_U_WINNING_SON to the list

## Troubleshooting

### Can't Find Qt

**Solution**: Ensure Qt installation path is correct
```bash
# Check Qt installation
ls ~/Qt                                    # macOS/Linux
dir C:\Qt                                  # Windows
```

### CMake Error

**Error**: `CMake not found`
**Solution**: Install CMake or add to PATH

### Compilation Errors

**Error**: `cannot find -lQt6`
**Solution**: 
- Rebuild CMake files: Delete `build/` folder, recreate
- Ensure Qt bin folder is in PATH

### Application Won't Run

**Error**: `.so not found` or similar library error
**Solution**: Set library path
```bash
export LD_LIBRARY_PATH=$LD_LIBRARY_PATH:~/Qt/6.8.1/gcc_64/lib
./R_U_WINNING_SON
```

### Active Window Detection Not Working

**Windows**:
- Try running as administrator
- Check if antivirus is blocking

**Linux**:
- Ensure X11 is being used (not Wayland)
- Install libX11-dev

**macOS**:
- Grant accessibility permissions in System Preferences

### Timer Not Working

1. Check that working directory is writable
2. Verify JSON files are being created
3. Check file permissions: `ls -la *.json`

### No Sound Notification

1. Verify `Stook.mp3` exists in working directory
2. Check system volume is not muted
3. Check sound device is working: `aplay /usr/share/sounds/freedesktop/stereo/complete.oga`

### Application Crashes

1. Check console output for error messages
2. Verify all JSON files are valid
3. Try deleting JSON files to reset configuration
4. Check system resources (disk space, RAM)

## Uninstallation

### Linux/macOS
```bash
# Delete the application directory
rm -rf ~/R_U_WINNING_SON

# Remove shortcuts/launchers if created
rm ~/.local/share/applications/R_U_WINNING_SON.desktop  # Linux
```

### Windows
1. Delete the application folder
2. Remove shortcuts from Start Menu
3. Run `reg delete` commands if registry entries were added

## Getting Help

1. Check the [README.md](../README.md) for overview
2. Read [DEVELOPMENT.md](DEVELOPMENT.md) for architecture details
3. Open an issue on GitHub with:
   - Your OS and version
   - Qt version
   - CMake version
   - Complete error message
   - Steps to reproduce

---

Last Updated: January 2026
