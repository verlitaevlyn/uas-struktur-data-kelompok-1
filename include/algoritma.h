#pragma once

#include "graph.h"
#include "location.h"

#include <string>
#include <vector>

namespace campus_algorithms {

enum class RouteSearchResult {
    found,
    invalidLocation,
    noRoute,
    queueFailure,
    inconsistentGraph
};

RouteSearchResult findShortestRoute(
    const CampusGraph& graph,
    int startId,
    int destinationId,
    std::vector<int>& route
);

const Location* linearSearchByName(
    const std::vector<Location>& locations,
    const std::string& name
);

void mergeSortLocations(std::vector<Location>& locations);

}
