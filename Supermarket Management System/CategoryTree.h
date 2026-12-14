#ifndef CATEGORY_TREE_H
#define CATEGORY_TREE_H

#include <string>
#include <vector>
#include <iostream>

using namespace std;

/**
 * Name: CategoryTree
 * Class: CategoryTree
 * Data Structure Type: General tree, n-ary tree
 * Purpose: to organize supermarket categories and subcategories in a hierarchical structure.
 * Members: Node* root, Node, string name, vector<Node*>children, find(), display(), destroy(), addCategory()
 */
class CategoryTree {
private:
    struct Node {
        string name;
        vector<Node*> children;
        explicit Node(const string& name) : name(name) {}
    };

    Node* root;
    Node* find(Node* node, const string& name) {
        if (node == nullptr) return nullptr;
        if (node->name == name) return node;
        for (Node* child : node->children) {
            Node* result = find(child, name);
            if (result != nullptr) return result;
        }
        return nullptr;
    }

    void display(Node* node, int depth) const {
        if (node == nullptr) return;
        cout << string(depth * 2, ' ') << "- "
                  << node->name << '\n';
        for (Node* child : node->children) display(child, depth + 1);
    }

    void destroy(Node* node) {
        if (node == nullptr) return;
        for (Node* child : node->children) destroy(child);
        delete node;
    }

public:
    explicit CategoryTree(const string& rootName)
        : root(new Node(rootName)) {}

    ~CategoryTree() { destroy(root); }

    bool addCategory(const string& parent,
                    const string& child) {
        Node* parentNode = find(root, parent);

        if (parentNode == nullptr) {
            return false;
        }

        for (Node* existingChild : parentNode->children) {
            if (existingChild->name == child) {
                return false;
            }
        }

        parentNode->children.push_back(new Node(child));
        return true;
    }

    void display() const { display(root, 0); }
};

#endif
