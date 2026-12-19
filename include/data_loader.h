#pragma once

#include "location.h"

#include <string>
#include <vector>

bool loadLocations(
    const std::string& filePath,
    std::vector<Location>& locations,
    std::string& errorMessage
);
