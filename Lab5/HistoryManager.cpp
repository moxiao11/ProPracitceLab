#include "HistoryManager.h"

HistoryManager::HistoryManager() {
    // Initialization if needed
}

void HistoryManager::visit(const std::string& url) {
    // TODO: Add the url to recentHistory and update its count in visitCounts


    std::cout << "Visited: " << url << std::endl;
}



void HistoryManager::clearHistory(const std::string& url) {
    // TODO: Remove all instances of the url from recentHistory and its entry in visitCounts


    std::cout << "Cleared all records for: " << url << std::endl;
}


void HistoryManager::addToFavorites(const std::string& url) {
    // TODO: Add the url to the favorites vector


    std::cout << "Added to favorites: " << url << std::endl;
}


std::string HistoryManager::getMostVisited() const {
    // TODO: Traverse visitCounts to find and return the URL with the highest frequency
    // Return "None" if the map is empty.


    return ""; // Placeholder
}

void HistoryManager::deduplicateFavorites() {
    // TODO: Remove duplicate URLs from the favorites vector.
    // Hint: Use std::sort followed by std::unique and erase.


    std::cout << "Favorites deduplicated.\n";
}

void HistoryManager::searchByKeyword(const std::string& key) const {
    std::cout << "--- Search results for '" << key << "' ---\n";
    // TODO: Iterate through recentHistory and print URLs that contain the keyword 'key'
    // Hint: Use std::string::find()
}

void HistoryManager::undoLastVisit() {
    // TODO: Remove the last visited URL from recentHistory and decrement its count in visitCounts
    // If the count reaches 0, remove the key from the map.


}


void HistoryManager::displayStatistics() const {
    std::cout << "\n--- Statistics ---\n";
    if (visitCounts.empty()) {
        std::cout << "No statistics available.\n";
        return;
    }
    for (const auto& p : visitCounts)
        std::cout << p.first << ": " << p.second << " times\n";
}

void HistoryManager::displayRecentHistory() const {
    std::cout << "\n--- Full History (List) ---\n";
    if (recentHistory.empty()) {
        std::cout << "History is empty.\n";
        return;
    }
    for (const auto& url : recentHistory) std::cout << " > " << url << std::endl;
}

void HistoryManager::displayFavoritesSorted() const {
    std::cout << "\n--- Favorites (Sorted) ---\n";
    if (favorites.empty()) {
        std::cout << "Favorites list is empty.\n";
        return;
    }
    std::vector<std::string> temp = favorites;
    std::sort(temp.begin(), temp.end());
    for (const auto& f : temp) std::cout << " * " << f << std::endl;
}