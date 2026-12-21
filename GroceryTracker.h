// John O'Brien
// CS 210 - Activity 7-3 Project Three: Corner Grocer
// Define the operations available to the menu while protecting purchase counts.

#pragma once

#include <cstddef>
#include <iosfwd>
#include <map>
#include <string>

class GroceryTracker {
public:
    // Count purchases from the daily file and save the backup before use.
    GroceryTracker(const std::string& inputPath, const std::string& backupPath);

    // Return the number of purchases for an item, or zero for an unknown name.
    std::size_t frequencyOf(const std::string& item) const;

    // Send the alphabetical counts to either the screen or the backup file.
    void writeCounts(std::ostream& output) const;

    // Show one star for every purchase of each item.
    void printHistogram(std::ostream& output) const;

private:
    std::map<std::string, std::size_t> counts; // Purchases grouped by standardized item name.

    // Use the same capitalization for file entries and searches.
    static std::string formatName(std::string item);
};
