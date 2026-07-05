#ifndef BST_H
#define BST_H

#include <functional>
#include <initializer_list>
#include <iostream>

class BST {
public:
    class Node {
    public:
        Node(int value, Node* left, Node* right);
        Node();
        Node(const Node& node);

        int value;
        Node* left;
        Node* right;

        friend std::ostream& operator<<(std::ostream& os, const Node& node);

        // A node can be compared against a plain int from either side.
        bool operator>(int other) const;
        bool operator>=(int other) const;
        bool operator<(int other) const;
        bool operator<=(int other) const;
        bool operator==(int other) const;
    };

    BST();
    BST(const BST& source);              // copy constructor
    BST(BST&& source) noexcept;          // move constructor
    BST(std::initializer_list<int> values);  // variadic-style build
    ~BST();

    BST& operator=(const BST& source);       // copy assignment
    BST& operator=(BST&& source) noexcept;   // move assignment

    Node*& get_root();
    void bfs(std::function<void(Node*& node)> func);
    size_t length();
    bool add_node(int value);
    Node** find_node(int value);
    Node** find_parrent(int value);
    Node** find_successor(int value);
    bool delete_node(int value);

    // ++bst / bst++ : increment every node's value by one.
    BST& operator++();       // prefix
    BST operator++(int);     // postfix

    friend std::ostream& operator<<(std::ostream& os, BST& bst);

private:
    Node* root;
};

// Free comparison operators so `int OP node` also works.
bool operator>(int lhs, const BST::Node& node);
bool operator>=(int lhs, const BST::Node& node);
bool operator<(int lhs, const BST::Node& node);
bool operator<=(int lhs, const BST::Node& node);
bool operator==(int lhs, const BST::Node& node);

#endif  // BST_H
