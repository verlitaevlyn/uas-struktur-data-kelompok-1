#include "data_loader.h"

#include <charconv>
#include <fstream>
#include <string>
#include <system_error>

namespace {

std::string trim(const std::string& value) {
    const std::string whitespace = " \t\r\n";
    const std::size_t first = value.find_first_not_of(whitespace);
    if (first == std::string::npos) {
        return "";
    }

    const std::size_t last = value.find_last_not_of(whitespace);
    return value.substr(first, last - first + 1);
}

bool parsePositiveId(const std::string& text, int& id) {
    if (text.empty()) {
        return false;
    }

    const char* begin = text.data();
    const char* end = begin + text.size();
    const auto result = std::from_chars(begin, end, id);
    return result.ec == std::errc{} && result.ptr == end && id > 0;
}

}

bool loadLocations(
    const std::string& filePath,
    std::vector<Location>& locations,
    std::string& errorMessage
) {
    std::ifstream input(filePath);
    if (!input) {
        errorMessage = "Tidak dapat membuka file data: " + filePath;
        return false;
    }

    std::vector<Location> loadedLocations;
    std::string line;
    std::size_t lineNumber = 0;

    while (std::getline(input, line)) {
        ++lineNumber;
        const std::string record = trim(line);
        if (record.empty() || record[0] == '#') {
            continue;
        }

        const std::size_t separator = record.find('|');
        if (separator == std::string::npos ||
            record.find('|', separator + 1) != std::string::npos) {
            errorMessage = "Format data salah pada baris " + std::to_string(lineNumber) +
                "; gunakan ID|Nama.";
            return false;
        }

        const std::string idText = trim(record.substr(0, separator));
        const std::string name = trim(record.substr(separator + 1));
        int id = 0;
        if (!parsePositiveId(idText, id) || name.empty()) {
            errorMessage = "ID atau nama lokasi tidak valid pada baris " +
                std::to_string(lineNumber) + ".";
            return false;
        }

        for (const Location& existing : loadedLocations) {
            if (existing.id == id) {
                errorMessage = "ID lokasi duplikat pada baris " +
                    std::to_string(lineNumber) + ".";
                return false;
            }
        }

        loadedLocations.push_back({id, name});
    }

    if (input.bad()) {
        errorMessage = "Terjadi kesalahan saat membaca file data: " + filePath;
        return false;
    }

    locations.swap(loadedLocations);
    errorMessage.clear();
    return true;
}
