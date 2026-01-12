#include "functions.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <algorithm>
#include "json.hpp"

using json = nlohmann::json;

Functions::Functions() {
    // Constructor implementation (if any)
}



// Function to create a JSON file with black and white lists
void createJsonFile(const std::string& filename) {
    json jsonObject;

    // Create empty lists
    jsonObject["black_list"] = json::array();
    jsonObject["white_list"] = json::array();

    // Write to file
    std::ofstream file(filename);
    if (file.is_open()) {
        file << jsonObject.dump(4);
        file.close();
        std::cout << "JSON file successfully created: " << filename << std::endl;
    } else {
        std::cerr << "Error creating file: " << filename << std::endl;
    }
}

// Function to check if an element is in the list
std::string checkElementInList(const std::string& filename, const std::string& element) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return "Error";
    }

    json jsonObject;
    file >> jsonObject;

    // Check if the element is in the black list
    if (std::find(jsonObject["black_list"].begin(), jsonObject["black_list"].end(), element) != jsonObject["black_list"].end()) {
        return "Element found in the black list";
    }

    // Check if the element is in the white list
    if (std::find(jsonObject["white_list"].begin(), jsonObject["white_list"].end(), element) != jsonObject["white_list"].end()) {
        return "Element found in the white list";
    }

    return "Element not found in the lists";
}

// Function to add an element to a list
void addElementToList(const std::string& filename, const std::string& element, const std::string& listType) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    json jsonObject;
    file >> jsonObject;
    file.close();

    // Check which list to add the element to
    if (listType == "black") {
        jsonObject["black_list"].push_back(element);
        std::cout << "Element added to the black list." << std::endl;
    } else if (listType == "white") {
        jsonObject["white_list"].push_back(element);
        std::cout << "Element added to the white list." << std::endl;
    } else {
        std::cerr << "Invalid list type. Use 'black' or 'white'." << std::endl;
        return;
    }

    // Save changes to the file
    std::ofstream outFile(filename);
    outFile << jsonObject.dump(4);
    outFile.close();
}

// Function to remove an element from a list
void removeElementFromList(const std::string& filename, const std::string& element, const std::string& listType) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return;
    }

    json jsonObject;
    file >> jsonObject;
    file.close();

    // Remove the element from the correct list
    if (listType == "black") {
        auto& blackList = jsonObject["black_list"];
        auto it = std::find(blackList.begin(), blackList.end(), element);
        if (it != blackList.end()) {
            blackList.erase(it);
            std::cout << "Element removed from the black list." << std::endl;
        } else {
            std::cout << "Element not found in the black list." << std::endl;
        }
    } else if (listType == "white") {
        auto& whiteList = jsonObject["white_list"];
        auto it = std::find(whiteList.begin(), whiteList.end(), element);
        if (it != whiteList.end()) {
            whiteList.erase(it);
            std::cout << "Element removed from the white list." << std::endl;
        } else {
            std::cout << "Element not found in the white list." << std::endl;
        }
    } else {
        std::cerr << "Invalid list type. Use 'black' or 'white'." << std::endl;
        return;
    }

    // Save changes to the file
    std::ofstream outFile(filename);
    outFile << jsonObject.dump(4);
    outFile.close();
}


// Function to return all elements from the specified list
std::vector<std::string> getAllElementsInList(const std::string& filename, const std::string& listType) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error opening file: " << filename << std::endl;
        return {};
    }

    json jsonObject;
    file >> jsonObject;
    file.close();

    std::vector<std::string> elements;

    // Get elements from the correct list
    if (listType == "black") {
        for (const auto& element : jsonObject["black_list"]) {
            elements.push_back(element.get<std::string>()); // Add elements to the vector
        }
    } else if (listType == "white") {
        for (const auto& element : jsonObject["white_list"]) {
            elements.push_back(element.get<std::string>()); // Add elements to the vector
        }
    } else {
        std::cerr << "Invalid list type. Use 'black' or 'white'." << std::endl;
    }

    return elements;
}
// int main() {
//     // JSON filename
//     std::string filename = "lists.json";

//     // Create file with empty lists
//     createJsonFile(filename);

//     // Add elements to lists
//     addElementToList(filename, "bad_guy_1", "black");
//     addElementToList(filename, "good_guy_1", "white");

//     // Check if element exists in lists
//     std::cout << checkElementInList(filename, "bad_guy_1") << std::endl;
//     std::cout << checkElementInList(filename, "good_guy_2") << std::endl;

//     // Output all elements from black list
//     printAllElementsInList(filename, "black");

//     // Remove element from list
//     removeElementFromList(filename, "bad_guy_1", "black");

//     // Output all elements from black list after removal
//     printAllElementsInList(filename, "black");

//     return 0;
// }


#ifdef _WIN32
#include <windows.h>
#include <codecvt>
#include <tchar.h>

std::string Functions::GetActiveWindowProcess() {
    HWND hWnd = GetForegroundWindow();
    if (IsWindowVisible(hWnd)) {
        DWORD processID;
        GetWindowThreadProcessId(hWnd, &processID);

        TCHAR windowTitle[256];
        GetWindowText(hWnd, windowTitle, sizeof(windowTitle) / sizeof(TCHAR));

        if (_tcslen(windowTitle) > 0) {
            std::wstring wstr(windowTitle);
            std::wstring_convert<std::codecvt_utf8<wchar_t>, wchar_t> convert;
            std::string str = convert.to_bytes(wstr);

            return str;
        }
    }
    return "Nothing";
}
#elif __linux__
#include <X11/Xlib.h>

std::string Functions::GetActiveWindowProcess() {
    Display* display = XOpenDisplay(NULL);
    if (!display) return "Unknown";

    Window root = DefaultRootWindow(display);
    Window window;
    int revert;
    XGetInputFocus(display, &window, &revert);

    char* windowName;
    XFetchName(display, window, &windowName);

    std::string result = windowName ? std::string(windowName) : "Unknown";
    XFree(windowName);
    XCloseDisplay(display);
    return result;
}
#elif __APPLE__
#include <ApplicationServices/ApplicationServices.h>

std::string Functions::GetActiveWindowProcess() {
    CFArrayRef windowList = CGWindowListCopyWindowInfo(kCGWindowListOptionOnScreenOnly, kCGNullWindowID);
    if (windowList) {
        CFDictionaryRef windowInfo = (CFDictionaryRef)CFArrayGetValueAtIndex(windowList, 0);
        CFStringRef windowOwner = (CFStringRef)CFDictionaryGetValue(windowInfo, kCGWindowOwnerName);
        char buffer[256];
        CFStringGetCString(windowOwner, buffer, sizeof(buffer), kCFStringEncodingUTF8);
        CFRelease(windowList);
        return std::string(buffer);
    }
    return "Unknown";
}
#endif
