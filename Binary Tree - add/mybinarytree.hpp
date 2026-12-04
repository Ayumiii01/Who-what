#include <cstdlib>
#include <iostream>
#include <stdexcept>
#include "binarytree.hpp"
using namespace std;

class MyBinaryTree : public BinaryTree {
	node* root;
	int size;

	node* create_node(int e, node* parent) {
	    // TODO this helper method
	    node* n = new node(e);
	    n->elem = e;
	    n->left = nullptr;
	    n->right = nullptr;
	    size++;
	    return n;
	}

	public:
	node* addRoot(int e) {
        // TODO this method
        
        if(root) {
            throw logic_error("Already has root");    
        }
        
        root = new node(e);
        size++;
		return root;
	}

	node* addLeft(node* p, int e) {
        // TODO this method

        if(p->left) {
            throw logic_error(to_string(p->elem) + " already has left child");
        }
        p->left = new node(e, p);
        size++;
		return p->left;
	}

	node* addRight(node* p, int e) {
        // TODO this method

        if(p->right) {
            throw logic_error(to_string(p->elem) + " already has right child");
        }
        p->right = new node(e, p);
        size++;
		return p->right;
	}

    int getSize() {
        return size;
    }

	node* getRoot() {
		return root;
	}
};