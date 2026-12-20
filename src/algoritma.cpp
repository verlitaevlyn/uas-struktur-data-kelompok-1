#include "algoritma.h"

#include "queue.h"

#include <algorithm>
#include <cctype>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace {

std::string lowercase(const std::string& value) {
    std::string result = value;
    for (char& character : result) {
        character = static_cast<char>(
            std::tolower(static_cast<unsigned char>(character))
        );
    }
    return result;
}

std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

void mergeSortRange(
    std::vector<Location>& locations,
    std::vector<Location>& buffer,
    std::size_t begin,
    std::size_t end
) {
    if (end - begin < 2) {
        return;
    }

    const std::size_t middle = begin + (end - begin) / 2;
    mergeSortRange(locations, buffer, begin, middle);
    mergeSortRange(locations, buffer, middle, end);

    std::size_t left = begin;
    std::size_t right = middle;
    std::size_t output = begin;

    while (left < middle && right < end) {
        if (lowercase(locations[left].name) <= lowercase(locations[right].name)) {
            buffer[output++] = locations[left++];
        } else {
            buffer[output++] = locations[right++];
        }
    }
    while (left < middle) {
        buffer[output++] = locations[left++];
    }
    while (right < end) {
        buffer[output++] = locations[right++];
    }

    for (std::size_t index = begin; index < end; ++index) {
        locations[index] = buffer[index];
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
    if (startId == destinationId) {
        route.push_back(startId);
        return RouteSearchResult::found;
    }

    Queue pending;
    std::unordered_set<int> visited;
    std::unordered_map<int, int> parent;
    visited.insert(startId);
    parent.emplace(startId, -1);
    if (!pending.enqueue(startId)) {
        return RouteSearchResult::queueFailure;
    }

    bool found = false;
    int current = 0;
    while (!pending.isEmpty()) {
        if (!pending.dequeue(current)) {
            return RouteSearchResult::queueFailure;
        }
        if (current == destinationId) {
            found = true;
            break;
        }

        const std::vector<int>* neighbors = graph.getNeighbors(current);
        if (neighbors == nullptr) {
            return RouteSearchResult::inconsistentGraph;
        }
        for (const int neighbor : *neighbors) {
            if (!graph.hasLocation(neighbor)) {
                return RouteSearchResult::inconsistentGraph;
            }
            if (visited.insert(neighbor).second) {
                parent.emplace(neighbor, current);
                if (!pending.enqueue(neighbor)) {
                    return RouteSearchResult::queueFailure;
                }
            }
        }
    }

    if (!found) {
        return RouteSearchResult::noRoute;
    }

    std::vector<int> reversedRoute;
    for (int locationId = destinationId; locationId != -1;) {
        reversedRoute.push_back(locationId);
        const auto previous = parent.find(locationId);
        if (previous == parent.end()) {
            return RouteSearchResult::inconsistentGraph;
        }
        locationId = previous->second;
    }

    std::reverse(reversedRoute.begin(), reversedRoute.end());
    route.swap(reversedRoute);
    return RouteSearchResult::found;
}

const Location* linearSearchByName(
    const std::vector<Location>& locations,
    const std::string& name
) {
    const std::string query = lowercase(trim(name));
    if (query.empty()) {
        return nullptr;
    }

    for (const Location& location : locations) {
        if (lowercase(location.name).find(query) != std::string::npos) {
            return &location;
        }
    }
    return nullptr;
}

void mergeSortLocations(std::vector<Location>& locations) {
    if (locations.size() < 2) {
        return;
    }

    std::vector<Location> buffer(locations.size());
    mergeSortRange(locations, buffer, 0, locations.size());
}

}
