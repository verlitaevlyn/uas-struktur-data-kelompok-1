#include "campus_manager.h"

#include <algorithm>
#include <cctype>

void CampusManager::buildFromLocations(const std::vector<Location>& locations) {
    bst_.buildFromLocations(locations);
    graph_.buildFromLocations(locations);
}

bool CampusManager::addLocation(const Location& loc) {
    const bool nameIsBlank = std::all_of(
        loc.name.begin(),
        loc.name.end(),
        [](unsigned char character) {
            return std::isspace(character) != 0;
        }
    );
    if (loc.id <= 0 || nameIsBlank ||
        bst_.findById(loc.id) != nullptr || graph_.hasLocation(loc.id)) {
        return false;
    }

    if (!bst_.insert(loc)) {
        return false;
    }

    if (!graph_.addLocation(loc.id)) {
        bst_.removeById(loc.id);
        return false;
    }

    return true;
}

bool CampusManager::removeLocationById(int id) {
    bool removedFromBst = bst_.removeById(id);
    bool removedFromGraph = graph_.removeLocation(id);
    return removedFromBst || removedFromGraph;
}

const Location* CampusManager::findLocationById(int id) const {
    return bst_.findById(id);
}

bool CampusManager::addPath(int idA, int idB) {
    return graph_.addEdge(idA, idB);
}

bool CampusManager::removePath(int idA, int idB) {
    return graph_.removeEdge(idA, idB);
}

const std::vector<int>* CampusManager::getNeighbors(int id) const {
    return graph_.getNeighbors(id);
}
