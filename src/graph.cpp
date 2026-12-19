#include "graph.h"
#include <algorithm>

void CampusGraph::buildFromLocations(const std::vector<Location>& locations) {
    adj_.clear();
    for (const Location& loc : locations) {
        adj_[loc.id];
    }
}

bool CampusGraph::addLocation(int id) {
    return adj_.emplace(id, std::vector<int>{}).second;
}

bool CampusGraph::removeLocation(int id) {
    auto it = adj_.find(id);
    if (it == adj_.end()) {
        return false;
    }

    for (auto& [nodeId, neighbors] : adj_) {
        if (nodeId == id) {
            continue;
        }
        neighbors.erase(
            std::remove(neighbors.begin(), neighbors.end(), id),
            neighbors.end()
        );
    }

    adj_.erase(it);
    return true;
}

bool CampusGraph::hasLocation(int id) const {
    return adj_.find(id) != adj_.end();
}

bool CampusGraph::addEdge(int idA, int idB) {
    if (idA == idB || !hasLocation(idA) || !hasLocation(idB)) {
        return false;
    }

    auto& listA = adj_[idA];
    if (std::find(listA.begin(), listA.end(), idB) != listA.end()) {
        return false;
    }

    listA.push_back(idB);
    adj_[idB].push_back(idA);
    return true;
}

bool CampusGraph::removeEdge(int idA, int idB) {
    if (!hasLocation(idA) || !hasLocation(idB)) {
        return false;
    }

    auto& listA = adj_[idA];
    auto itA = std::remove(listA.begin(), listA.end(), idB);
    if (itA == listA.end()) {
        return false;
    }
    listA.erase(itA, listA.end());

    auto& listB = adj_[idB];
    listB.erase(std::remove(listB.begin(), listB.end(), idA), listB.end());
    return true;
}

bool CampusGraph::hasEdge(int idA, int idB) const {
    auto it = adj_.find(idA);
    if (it == adj_.end()) {
        return false;
    }
    const auto& listA = it->second;
    return std::find(listA.begin(), listA.end(), idB) != listA.end();
}

const std::vector<int>* CampusGraph::getNeighbors(int id) const {
    auto it = adj_.find(id);
    if (it == adj_.end()) {
        return nullptr;
    }
    return &it->second;
}
