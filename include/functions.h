#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <algorithm>
#include "json.hpp"
#include <iostream>
#include <chrono>
#define NOCRYPT
#define NOGDI
#include <windows.h> // Or other WinAPI files
#undef NOCRYPT
#undef NOGDI

using namespace std;
using namespace chrono;



using json = nlohmann::json;

class Functions
{
public:
    Functions();

    std::string GetActiveWindowProcess();

    void createJsonFile() {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "default.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        if (std::filesystem::exists(filepath)) {
            std::cerr << "File already exists: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        jsonObject["black_list"] = json::array();
        jsonObject["white_list"] = json::array();

        std::ofstream outFile(filepath);
        if (outFile.is_open()) {
            outFile << jsonObject.dump(4);  // Write JSON object with indentation
            outFile.close();
            std::cout << "File successfully created at: " << filepath << std::endl;
        } else {
            std::cerr << "Error creating file at: " << filepath << std::endl;
        }
    }

    // Function to check if an element exists in the lists
    std::string checkElementInList(const std::string& element) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "default.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return "Error";
        }

        json jsonObject;
        file >> jsonObject;

        // Check if element is in the black list
        if (std::find(jsonObject["black_list"].begin(), jsonObject["black_list"].end(), element) != jsonObject["black_list"].end()) {
            return "Element found in the black list";
        }

        // Check if element is in the white list
        if (std::find(jsonObject["white_list"].begin(), jsonObject["white_list"].end(), element) != jsonObject["white_list"].end()) {
            return "Element found in the white list";
        }

        return "Element not found in the lists";
    }

    // Function to add an element to a list
    void addElementToList(const std::string& element, const std::string& listType) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "default.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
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

        // Save changes to file
        std::ofstream outFile(filepath);
        outFile << jsonObject.dump(4);
        outFile.close();
    }

    // Function to remove an element from a list
    void removeElementFromList(const std::string& element, const std::string& listType) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "default.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        file >> jsonObject;
        file.close();

        // Check which list to remove the element from
        if (listType == "black") {
            auto& blackList = jsonObject["black_list"];
            blackList.erase(std::remove(blackList.begin(), blackList.end(), element), blackList.end());
            std::cout << "Element removed from the black list." << std::endl;
        } else if (listType == "white") {
            auto& whiteList = jsonObject["white_list"];
            whiteList.erase(std::remove(whiteList.begin(), whiteList.end(), element), whiteList.end());
            std::cout << "Element removed from the white list." << std::endl;
        } else {
            std::cerr << "Invalid list type. Use 'black' or 'white'." << std::endl;
            return;
        }

        // Save changes to file
        std::ofstream outFile(filepath);
        outFile << jsonObject.dump(4);
        outFile.close();
    }

    // Function to get all elements from the list
    std::vector<std::string> getAllElementsInList(const std::string& listType) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "default.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return {};
        }

        json jsonObject;
        file >> jsonObject;
        file.close();

        std::vector<std::string> elements;

        // Check if the required list exists in the file
        if (listType == "black") {
            if (jsonObject.contains("black_list") && jsonObject["black_list"].is_array()) {
                for (const auto& element : jsonObject["black_list"]) {
                    elements.push_back(element.get<std::string>());
                }
            } else {
                std::cerr << "'black_list' array not found or is not an array in the file." << std::endl;
            }
        } else if (listType == "white") {
            if (jsonObject.contains("white_list") && jsonObject["white_list"].is_array()) {
                for (const auto& element : jsonObject["white_list"]) {
                    elements.push_back(element.get<std::string>());
                }
            } else {
                std::cerr << "'white_list' array not found or is not an array in the file." << std::endl;
            }
        } else {
            std::cerr << "Invalid list type. Use 'black' or 'white'." << std::endl;
        }

        return elements;
    }

    std::string convertMilliseconds(long long milliseconds) {
        // Calculate the number of hours, minutes, seconds, and milliseconds
        long long hours = milliseconds / (1000 * 60 * 60);
        milliseconds %= (1000 * 60 * 60);
        long long minutes = milliseconds / (1000 * 60);
        milliseconds %= (1000 * 60);
        long long seconds = milliseconds / 1000;
        long long millis = milliseconds % 1000;

        // Create the string using stringstream
        std::stringstream ss;
        ss << std::setfill('0') << std::setw(2) << hours << ":"
           << std::setfill('0') << std::setw(2) << minutes << ":"
           << std::setfill('0') << std::setw(2) << seconds << "."
           << std::setfill('0') << std::setw(3) << millis;

        return ss.str();
    }






    void createJsonFileT() {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "task.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        if (std::filesystem::exists(filepath)) {
            std::cerr << "File already exists: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        jsonObject["work_list"] = json::array();
        jsonObject["game_list"] = json::array();

        std::ofstream outFile(filepath);
        if (outFile.is_open()) {
            outFile << jsonObject.dump(4);  // Write JSON object with indentation
            outFile.close();
            std::cout << "File successfully created at: " << filepath << std::endl;
        } else {
            std::cerr << "Error creating file at: " << filepath << std::endl;
        }
    }

    // Function to check if an element exists in the lists
    std::string checkElementInListT(const std::string& element) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "task.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return "Error";
        }

        json jsonObject;
        file >> jsonObject;

        // Check if element is in the game list
        if (std::find(jsonObject["game_list"].begin(), jsonObject["game_list"].end(), element) != jsonObject["game_list"].end()) {
            return "Element found in the game list";
        }

        // Check if element is in the work list
        if (std::find(jsonObject["work_list"].begin(), jsonObject["work_list"].end(), element) != jsonObject["work_list"].end()) {
            return "Element found in the work list";
        }

        return "Element not found in the lists";
    }

    // Function to add an element to a list
    void addElementToListT(const std::string& element, const std::string& listType) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "task.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        file >> jsonObject;
        file.close();

        // Check which list to add the element to
        if (listType == "game") {
            jsonObject["game_list"].push_back(element);
            std::cout << "Element added to the game list." << std::endl;
        } else if (listType == "work") {
            jsonObject["work_list"].push_back(element);
            std::cout << "Element added to the work list." << std::endl;
        } else {
            std::cerr << "Invalid list type. Use 'game' or 'work'." << std::endl;
            return;
        }

        // Save changes to file
        std::ofstream outFile(filepath);
        outFile << jsonObject.dump(4);
        outFile.close();
    }

    // Function to remove an element from a list
    void removeElementFromListT(const std::string& element, const std::string& listType) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "task.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        file >> jsonObject;
        file.close();

        // Check which list to remove the element from
        if (listType == "game") {
            auto& gameList = jsonObject["game_list"];
            gameList.erase(std::remove(gameList.begin(), gameList.end(), element), gameList.end());
            std::cout << "Element removed from the game list." << std::endl;
        } else if (listType == "work") {
            auto& workList = jsonObject["work_list"];
            workList.erase(std::remove(workList.begin(), workList.end(), element), workList.end());
            std::cout << "Element removed from the work list." << std::endl;
        } else {
            std::cerr << "Invalid list type. Use 'game' or 'work'." << std::endl;
            return;
        }

        // Save changes to file
        std::ofstream outFile(filepath);
        outFile << jsonObject.dump(4);
        outFile.close();
    }
    // Function to get all elements from the list
    std::vector<std::string> getAllElementsInListT(const std::string& listType) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "task.json";  // Default filename
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return {};
        }

        json jsonObject;
        file >> jsonObject;
        file.close();

        std::vector<std::string> elements;

        // Check if the required list exists in the file
        if (listType == "game") {
            if (jsonObject.contains("game_list") && jsonObject["game_list"].is_array()) {
                for (const auto& element : jsonObject["game_list"]) {
                    elements.push_back(element.get<std::string>());
                }
            } else {
                std::cerr << "'game_list' array not found or is not an array in the file." << std::endl;
            }
        } else if (listType == "work") {
            if (jsonObject.contains("work_list") && jsonObject["work_list"].is_array()) {
                for (const auto& element : jsonObject["work_list"]) {
                    elements.push_back(element.get<std::string>());
                }
            } else {
                std::cerr << "'work_list' array not found or is not an array in the file." << std::endl;
            }
        } else {
            std::cerr << "Invalid list type. Use 'game' or 'work'." << std::endl;
        }

        return elements;
    }



    void initializeTimerFile(int initialTimer) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "timer_config.json";  // New file name
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        if (std::filesystem::exists(filepath)) {
            std::cerr << "File already exists: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        jsonObject["timer"] = initialTimer;  // Add Timer value to JSON

        std::ofstream outFile(filepath);
        if (outFile.is_open()) {
            outFile << jsonObject.dump(4);  // Write JSON object with indentation
            outFile.close();
            std::cout << "Timer configuration file created at: " << filepath << std::endl;
        } else {
            std::cerr << "Error creating file at: " << filepath << std::endl;
        }
    }

    // Function to get Timer value from the new JSON file
    int readTimerValue() {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "timer_config.json";  // New file name
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        if (!std::filesystem::exists(filepath)) {
            std::cerr << "File not found: " << filepath << std::endl;
            return -1; // Return -1 if file not found
        }

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return -1; // Return -1 if failed to open file
        }

        json jsonObject;
        file >> jsonObject;

        if (jsonObject.contains("timer") && jsonObject["timer"].is_number_integer()) {
            return jsonObject["timer"];
        } else {
            std::cerr << "Timer not found or is not an integer in the file." << std::endl;
            return -1; // Return -1 if Timer not found
        }
    }

    // Function to update Timer value in the new JSON file
    void updateTimerValue(int newTimerValue) {
        std::filesystem::path appDir = std::filesystem::current_path();  // Get path to current directory
        std::string filename = "timer_config.json";  // New file name
        std::filesystem::path filepath = appDir / filename;  // Full path to file

        if (!std::filesystem::exists(filepath)) {
            std::cerr << "File not found: " << filepath << std::endl;
            return;
        }

        std::ifstream file(filepath);
        if (!file.is_open()) {
            std::cerr << "Error opening file: " << filepath << std::endl;
            return;
        }

        json jsonObject;
        file >> jsonObject;
        file.close();

        jsonObject["timer"] = newTimerValue;  // Update Timer value

        std::ofstream outFile(filepath);
        if (outFile.is_open()) {
            outFile << jsonObject.dump(4);  // Rewrite file with new Timer value
            outFile.close();
            std::cout << "Timer value updated to: " << newTimerValue << std::endl;
        } else {
            std::cerr << "Error writing to file: " << filepath << std::endl;
        }
    }











    // Function to get current time
    steady_clock::time_point getCurrentTime() {
        return steady_clock::now();
    }

    // Function to calculate elapsed milliseconds
    int calculateMillisecondsElapsed(steady_clock::time_point pastTime) {
        auto currentTime = getCurrentTime();
        auto duration = duration_cast<milliseconds>(currentTime - pastTime);
        return duration.count();
    }

};

#endif // FUNCTIONS_H
