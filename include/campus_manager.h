#pragma once

#include "bst.h"
#include "graph.h"
#include "location.h"
#include <vector>

class CampusManager {
public:
    void buildFromLocations(const std::vector<Location>& locations);

    bool addLocation(const Location& loc);
    bool removeLocationById(int id);
    const Location* findLocationById(int id) const;

    bool addPath(int idA, int idB);
    bool removePath(int idA, int idB);
    const std::vector<int>* getNeighbors(int id) const;

    const LocationBst& bst() const { return bst_; }
    const CampusGraph& graph() const { return graph_; }

private:
    LocationBst bst_;
    CampusGraph graph_;
};
