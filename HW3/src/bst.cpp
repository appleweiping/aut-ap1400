#include "bst.h"

#include <iomanip>
#include <queue>
#include <string>
#include <vector>

// ======================= BST::Node =======================

BST::Node::Node(int value, Node* left, Node* right)
    : value{value}, left{left}, right{right} {}

BST::Node::Node() : value{0}, left{nullptr}, right{nullptr} {}

BST::Node::Node(const Node& node)
    : value{node.value}, left{node.left}, right{node.right} {}

std::ostream& operator<<(std::ostream& os, const BST::Node& node) {
    os << std::left << std::setw(17) << &node << "=> value:" << std::setw(10)
       << node.value << "left:" << std::setw(17) << node.left
       << "right:" << std::setw(17) << node.right;
    return os;
}

bool BST::Node::operator>(int other) const { return value > other; }
bool BST::Node::operator>=(int other) const { return value >= other; }
bool BST::Node::operator<(int other) const { return value < other; }
bool BST::Node::operator<=(int other) const { return value <= other; }
bool BST::Node::operator==(int other) const { return value == other; }

bool operator>(int lhs, const BST::Node& node) { return lhs > node.value; }
bool operator>=(int lhs, const BST::Node& node) { return lhs >= node.value; }
bool operator<(int lhs, const BST::Node& node) { return lhs < node.value; }
bool operator<=(int lhs, const BST::Node& node) { return lhs <= node.value; }
bool operator==(int lhs, const BST::Node& node) { return lhs == node.value; }

// ======================= BST =======================

BST::BST() : root{nullptr} {}

BST::BST(const BST& source) : root{nullptr} {
    // Deep copy: replay the source in BFS order so structure is preserved.
    // (BFS visits parents before children, so add_node rebuilds the same tree.)
    const_cast<BST&>(source).bfs(
        [this](Node*& node) { this->add_node(node->value); });
}

BST::BST(BST&& source) noexcept : root{source.root} { source.root = nullptr; }

BST::BST(std::initializer_list<int> values) : root{nullptr} {
    for (int v : values)
        add_node(v);
}

BST::~BST() {
    std::vector<Node*> nodes;
    bfs([&nodes](BST::Node*& node) { nodes.push_back(node); });
    for (auto& node : nodes)
        delete node;
    root = nullptr;
}

BST& BST::operator=(const BST& source) {
    if (this == &source)
        return *this;
    // Tear down existing nodes.
    std::vector<Node*> nodes;
    bfs([&nodes](Node*& node) { nodes.push_back(node); });
    for (auto& node : nodes)
        delete node;
    root = nullptr;
    // Rebuild from source in BFS order.
    const_cast<BST&>(source).bfs(
        [this](Node*& node) { this->add_node(node->value); });
    return *this;
}

BST& BST::operator=(BST&& source) noexcept {
    if (this == &source)
        return *this;
    std::vector<Node*> nodes;
    bfs([&nodes](Node*& node) { nodes.push_back(node); });
    for (auto& node : nodes)
        delete node;
    root = source.root;
    source.root = nullptr;
    return *this;
}

BST::Node*& BST::get_root() { return root; }

void BST::bfs(std::function<void(Node*& node)> func) {
    if (root == nullptr)
        return;
    std::queue<Node*> q;
    q.push(root);
    while (!q.empty()) {
        Node* current{q.front()};
        q.pop();
        func(current);  // apply the user callback (by reference to the pointer)
        if (current->left != nullptr)
            q.push(current->left);
        if (current->right != nullptr)
            q.push(current->right);
    }
}

size_t BST::length() {
    size_t count{0};
    bfs([&count](Node*&) { ++count; });
    return count;
}

bool BST::add_node(int value) {
    Node** walker{&root};
    while (*walker != nullptr) {
        if (value == (*walker)->value)
            return false;  // duplicates are not allowed
        if (value < (*walker)->value)
            walker = &(*walker)->left;
        else
            walker = &(*walker)->right;
    }
    *walker = new Node(value, nullptr, nullptr);
    return true;
}

BST::Node** BST::find_node(int value) {
    Node** walker{&root};
    while (*walker != nullptr) {
        if (value == (*walker)->value)
            return walker;
        if (value < (*walker)->value)
            walker = &(*walker)->left;
        else
            walker = &(*walker)->right;
    }
    return nullptr;
}

BST::Node** BST::find_parrent(int value) {
    if (root == nullptr || root->value == value)
        return nullptr;
    Node** parent{&root};
    while (*parent != nullptr) {
        Node** next{value < (*parent)->value ? &(*parent)->left
                                             : &(*parent)->right};
        if (*next == nullptr)
            return nullptr;
        if ((*next)->value == value)
            return parent;
        parent = next;
    }
    return nullptr;
}

BST::Node** BST::find_successor(int value) {
    // Course definition (per tests): the in-order predecessor, i.e. the
    // right-most node of the target's left subtree.
    Node** target{find_node(value)};
    if (target == nullptr || (*target)->left == nullptr)
        return nullptr;
    Node** succ{&(*target)->left};
    while ((*succ)->right != nullptr)
        succ = &(*succ)->right;
    return succ;
}

bool BST::delete_node(int value) {
    Node** target{find_node(value)};
    if (target == nullptr)
        return false;

    Node* node{*target};

    if (node->left == nullptr && node->right == nullptr) {
        // Leaf: detach and delete.
        *target = nullptr;
        delete node;
    } else if (node->left == nullptr) {
        // Only right child: splice it in.
        *target = node->right;
        delete node;
    } else if (node->right == nullptr) {
        // Only left child: splice it in.
        *target = node->left;
        delete node;
    } else {
        // Two children: replace value with in-order predecessor (right-most
        // of the left subtree), then delete that predecessor node.
        Node** pred{&node->left};
        while ((*pred)->right != nullptr)
            pred = &(*pred)->right;
        Node* pred_node{*pred};
        node->value = pred_node->value;
        // The predecessor has no right child; splice its left child up.
        *pred = pred_node->left;
        delete pred_node;
    }
    return true;
}

BST& BST::operator++() {
    bfs([](Node*& node) { ++node->value; });
    return *this;
}

BST BST::operator++(int) {
    BST copy{*this};  // snapshot before incrementing
    bfs([](Node*& node) { ++node->value; });
    return copy;
}

std::ostream& operator<<(std::ostream& os, BST& bst) {
    os << std::string(80, '*') << std::endl;
    bst.bfs([&os](BST::Node*& node) { os << *node << std::endl; });
    os << "binary search tree size: " << bst.length() << std::endl;
    os << std::string(80, '*');
    return os;
}
