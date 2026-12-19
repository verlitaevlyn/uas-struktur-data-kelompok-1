#include "bst.h"

LocationBst::~LocationBst() {
    clear();
}

void LocationBst::buildFromLocations(const std::vector<Location>& locations) {
    clear();
    for (const Location& loc : locations) {
        insert(loc);
    }
}

bool LocationBst::insert(const Location& loc) {
    return insertNode(root_, loc);
}

bool LocationBst::insertNode(BstNode*& node, const Location& loc) {
    if (node == nullptr) {
        node = new BstNode(loc);
        return true;
    }
    if (loc.id < node->data.id) {
        return insertNode(node->left, loc);
    }
    if (loc.id > node->data.id) {
        return insertNode(node->right, loc);
    }
    return false;
}

BstNode* LocationBst::findMin(BstNode* node) {
    while (node != nullptr && node->left != nullptr) {
        node = node->left;
    }
    return node;
}

bool LocationBst::removeById(int id) {
    return removeNode(root_, id);
}

bool LocationBst::removeNode(BstNode*& node, int id) {
    if (node == nullptr) {
        return false;
    }
    if (id < node->data.id) {
        return removeNode(node->left, id);
    }
    if (id > node->data.id) {
        return removeNode(node->right, id);
    }

    if (node->left == nullptr) {
        BstNode* temp = node->right;
        delete node;
        node = temp;
        return true;
    }
    if (node->right == nullptr) {
        BstNode* temp = node->left;
        delete node;
        node = temp;
        return true;
    }

    BstNode* successor = findMin(node->right);
    node->data = successor->data;
    return removeNode(node->right, successor->data.id);
}

const Location* LocationBst::findById(int id) const {
    return searchNode(root_, id);
}

const Location* LocationBst::searchNode(const BstNode* node, int id) const {
    if (node == nullptr) {
        return nullptr;
    }
    if (id == node->data.id) {
        return &node->data;
    }
    if (id < node->data.id) {
        return searchNode(node->left, id);
    }
    return searchNode(node->right, id);
}

void LocationBst::clear() {
    clearNode(root_);
    root_ = nullptr;
}

void LocationBst::clearNode(BstNode* node) {
    if (node == nullptr) {
        return;
    }
    clearNode(node->left);
    clearNode(node->right);
    delete node;
}
