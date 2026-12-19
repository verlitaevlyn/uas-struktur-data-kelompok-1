#pragma once

#include "location.h"
#include <vector>

struct BstNode {
    Location data;
    BstNode* left = nullptr;
    BstNode* right = nullptr;

    explicit BstNode(const Location& loc) : data(loc) {}
};

class LocationBst {
public:
    LocationBst() = default;
    ~LocationBst();

    LocationBst(const LocationBst&) = delete;
    LocationBst& operator=(const LocationBst&) = delete;

    void buildFromLocations(const std::vector<Location>& locations);
    bool insert(const Location& loc);
    bool removeById(int id);
    const Location* findById(int id) const;
    void clear();

private:
    BstNode* root_ = nullptr;

    bool insertNode(BstNode*& node, const Location& loc);
    bool removeNode(BstNode*& node, int id);
    BstNode* findMin(BstNode* node);
    const Location* searchNode(const BstNode* node, int id) const;
    void clearNode(BstNode* node);
};
