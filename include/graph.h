#pragma once

#include "location.h"
#include <unordered_map>
#include <vector>

class CampusGraph {
public:
    void buildFromLocations(const std::vector<Location>& locations);
    bool addLocation(int id);
    bool removeLocation(int id);
    bool hasLocation(int id) const;

    bool addEdge(int idA, int idB);
    bool removeEdge(int idA, int idB);
    bool hasEdge(int idA, int idB) const;

    const std::vector<int>* getNeighbors(int id) const;

private:
    std::unordered_map<int, std::vector<int>> adj_;
};
