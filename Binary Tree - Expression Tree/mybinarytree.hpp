
#pragma once
#include <iostream>
#include <string>
#include "binarytree.hpp"
using namespace std;

class MyBinaryTree : public BinaryTree {
public:
    node* root;
    int size;

    // Creates a new node
    node* create_node(string e, node* parent) {
        node* n = new node;

        n->elem = e;
        n->left = nullptr;
        n->right = nullptr;
        n->parent = parent;

        return n;
    }

    MyBinaryTree() {
        root = nullptr;
        size = 0;
    }

    node* left(node* n) {
        return n->left;
    }

    node* addRoot(string e) {
        if (root != nullptr) {
            throw logic_error("Already has root");
        }

        root = create_node(e, nullptr);
        size++;

        return root;
    }

    node* addLeft(node* p, string e) {
        if (p->left != nullptr) {
            throw logic_error("Already has left child");
        }

        p->left = create_node(e, p);
        size++;

        return p->left;
    }

    node* addRight(node* p, string e) {
        if (p->right != nullptr) {
            throw logic_error("Already has right child");
        }

        p->right = create_node(e, p);
        size++;

        return p->right;
    }

    string getRoot() {
        if (root == nullptr) {
            return "";
        }

        return root->elem;
    }

    int evaluate() {
        if (root == nullptr) {
            throw logic_error("Tree is empty");
        }

        return root->evaluate();
    }

    void print() {
    cout << "Size: " << size << endl;

    if (root != nullptr) {
        printTree(root, "", 'R');
    }

    cout << "Status: " << (root != nullptr) << endl;
}

	void printTree(node* n, string prefix, char side) {
	    if (n == nullptr) {
	        return;
	    }
	
	    cout << prefix << "+--" << side << ": " << n->elem << endl;
	
	    printTree(n->left, prefix + "|   ", 'L');
	    printTree(n->right, prefix + "|   ", 'R');
	}
};
