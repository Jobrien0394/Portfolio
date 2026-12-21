// John O'Brien
// CS 210 - Activity 7-3 Project Three: Corner Grocer
// Count grocery purchases and generate the backup, list, and histogram.

#include "GroceryTracker.h"

#include <cctype>
#include <fstream>
#include <iomanip>
#include <stdexcept>

// Convert a single produce name to the title case used in the daily file.
std::string GroceryTracker::formatName(std::string item) {
    // Convert through unsigned char so the character functions receive valid values.
    for (std::size_t i = 0; i < item.size(); ++i) {
        const auto letter = static_cast<unsigned char>(item[i]); // Current character to convert.
        item[i] = static_cast<char>(i == 0 ? std::toupper(letter) : std::tolower(letter));
    }
    return item;
}

// Read inputPath once and save the completed totals to backupPath.
GroceryTracker::GroceryTracker(const std::string& inputPath, const std::string& backupPath) {
    std::ifstream purchases(inputPath); // Daily record of individual purchases.
    if (!purchases) {
        throw std::runtime_error("Cannot open " + inputPath + ". Check the working folder.");
    }

    // Each successful extraction represents one purchase, even on the last line.
    std::string item; // Single produce name read from the file.
    while (purchases >> item) {
        ++counts[formatName(item)];
    }

    // Leave any previous backup alone if the daily data is incomplete or empty.
    if (purchases.bad() || !purchases.eof()) {
        throw std::runtime_error("Could not finish reading " + inputPath);
    }
    if (counts.empty()) {
        throw std::runtime_error("No purchases found in " + inputPath);
    }

    std::ofstream backup(backupPath); // New snapshot of the day's totals.
    if (!backup) {
        throw std::runtime_error("Cannot create " + backupPath);
    }
    // Closing explicitly lets us detect buffered write failures before the menu opens.
    writeCounts(backup);
    backup.close();
    if (!backup) {
        throw std::runtime_error("Could not finish writing " + backupPath);
    }
}

// Look up the requested item without changing the daily totals.
std::size_t GroceryTracker::frequencyOf(const std::string& item) const {
    // find avoids creating a zero-count entry when the item is absent.
    const auto match = counts.find(formatName(item)); // Matching record or the end marker.
    return match == counts.end() ? 0 : match->second;
}

// Write one name and count per line to the selected output stream.
void GroceryTracker::writeCounts(std::ostream& output) const {
    // The map already orders the records alphabetically for both destinations.
    for (const auto& entry : counts) { // One item and its purchase count.
        output << entry.first << ' ' << entry.second << '\n';
    }
}

// Display aligned bars so the store can compare purchase frequencies.
void GroceryTracker::printHistogram(std::ostream& output) const {
    // Pad the labels to keep each bar at the same starting column.
    constexpr int labelWidth{14}; // Space for the longest name in the supplied file.
    for (const auto& entry : counts) { // Item and corresponding bar length.
        output << std::left << std::setw(labelWidth) << entry.first << ' '
               << std::string(entry.second, '*') << '\n';
    }
    output << std::right;
}
