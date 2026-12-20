#include "algoritma.h"

#include "queue.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

std::string lowercase(std::string text) {
    for (char& character : text) {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character))
        );
    }
    return text;
}

void mergeSortRange(
    std::vector<Location>& locations,
    std::vector<Location>& buffer,
    std::size_t first,
    std::size_t last
) {
    if (last - first < 2) {
        return;
    }

    const std::size_t middle = first + (last - first) / 2;
    mergeSortRange(locations, buffer, first, middle);
    mergeSortRange(locations, buffer, middle, last);

    for (std::size_t index = first; index < last; ++index) {
        buffer[index] = locations[index];
    }

    std::size_t left = first;
    std::size_t right = middle;
    std::size_t output = first;

    while (left < middle && right < last) {
        if (lowercase(buffer[left].name) <= lowercase(buffer[right].name)) {
            locations[output++] = buffer[left++];
        } else {
            locations[output++] = buffer[right++];
        }
    }

    while (left < middle) {
        locations[output++] = buffer[left++];
    }

    while (right < last) {
        locations[output++] = buffer[right++];
    }
}

}

namespace campus_algorithms {

RouteSearchResult findShortestRoute(
    const CampusGraph& graph,
    int startId,
    int destinationId,
    std::vector<int>& route
) {
    route.clear();
    if (!graph.hasLocation(startId) || !graph.hasLocation(destinationId)) {
        return RouteSearchResult::invalidLocation;
    }

    std::unordered_set<int> visited;
    std::unordered_map<int, int> parent;
    Queue frontier;

    visited.insert(startId);
    if (!frontier.enqueue(startId)) {
        return RouteSearchResult::queueFailure;
    }

    while (!frontier.isEmpty()) {
        int currentId = 0;
        if (!frontier.dequeue(currentId)) {
            return RouteSearchResult::queueFailure;
        }

        if (currentId == destinationId) {
            break;
        }

        const std::vector<int>* neighbors = graph.getNeighbors(currentId);
        if (neighbors == nullptr) {
            return RouteSearchResult::inconsistentGraph;
        }

        for (int neighborId : *neighbors) {
            if (visited.insert(neighborId).second) {
                parent.emplace(neighborId, currentId);
                if (!frontier.enqueue(neighborId)) {
                    return RouteSearchResult::queueFailure;
                }
            }
        }
    }

    if (visited.find(destinationId) == visited.end()) {
        return RouteSearchResult::noRoute;
    }

    std::vector<int> reversedRoute;
    int currentId = destinationId;
    while (currentId != startId) {
        reversedRoute.push_back(currentId);
        const auto parentIt = parent.find(currentId);
        if (parentIt == parent.end()) {
            return RouteSearchResult::inconsistentGraph;
        }
        currentId = parentIt->second;
    }
    reversedRoute.push_back(startId);

    std::reverse(reversedRoute.begin(), reversedRoute.end());
    route.swap(reversedRoute);
    return RouteSearchResult::found;
}

const Location* linearSearchByName(
    const std::vector<Location>& locations,
    const std::string& name
) {
    const std::string target = lowercase(name);
    for (const Location& location : locations) {
        if (lowercase(location.name) == target) {
            return &location;
        }
    }
    return nullptr;
}

void mergeSortLocations(std::vector<Location>& locations) {
    if (locations.size() < 2) {
        return;
    }

    std::vector<Location> buffer = locations;
    mergeSortRange(locations, buffer, 0, locations.size());
}

}
