// John O'Brien
// CS 210 - Activity 7-3 Project Three: Corner Grocer
// Help store staff compare produce sales by searching and displaying daily counts.

#include "GroceryTracker.h"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <sstream>
#include <string>

namespace {
    // Read one word per response and report when the input stream closes.
    bool readWord(const std::string& prompt, std::string& word) {
        std::string line; // Complete response, including any extra text.
        while (std::cout << prompt && std::getline(std::cin, line)) {
            // Reject blank lines and extra words without affecting the next prompt.
            std::istringstream response(line); // Splits the current line at whitespace.
            std::string extra; // Detects a second word on the same line.
            if ((response >> word) && !(response >> extra)) {
                return true;
            }
            std::cout << "Please enter one value.\n";
        }
        return false;
    }

    // Display the four actions in the order used by the store.
    void displayMenu() {
        // Keep the menu on its own line after each report.
        std::cout << "\n*** CORNER GROCER ***\n"
                  << "1. Find an item\n"
                  << "2. List all counts\n"
                  << "3. Show histogram\n"
                  << "4. Exit\n";
    }
}

// Prepare the day's data and handle menu requests until the user exits.
int main() {
    const std::string inputPath{"CS210_Project_Three_Input_File.txt"}; // Daily purchase file.
    const std::string backupPath{"frequency.dat"}; // Automatic summary file.

    try {
        // Finish the backup before accepting any menu choices.
        const GroceryTracker tracker(inputPath, backupPath); // Read-only totals for this session.
        std::string choice; // Entire menu token, so inputs like 2x cannot select option 2.
        while (true) {
            displayMenu();
            if (!readWord("Choice (1-4): ", choice) || choice == "4") {
                break;
            }

            // Use exact matches so each response selects at most one report.
            if (choice == "1") {
                std::string item; // Produce name entered by the user.
                if (!readWord("Item: ", item)) {
                    break;
                }
                std::cout << "Purchases: " << tracker.frequencyOf(item) << '\n';
            }
            else if (choice == "2") {
                std::cout << "\nDaily purchase counts\n";
                tracker.writeCounts(std::cout);
            }
            else if (choice == "3") {
                std::cout << "\nHistogram (* = 1 purchase)\n";
                tracker.printHistogram(std::cout);
            }
            else {
                std::cout << "Please choose 1, 2, 3, or 4.\n";
            }
        }
        std::cout << "Goodbye!\n";
    }
    catch (const std::exception& error) { // File or processing failure reported by the tracker.
        // Explain why the reports are unavailable and signal failure to the system.
        std::cerr << "Corner Grocer: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
