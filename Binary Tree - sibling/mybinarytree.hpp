#include <cstdlib>
#include <iostream>
#include "binarytree.hpp"
using namespace std;

class MyBinaryTree : public BinaryTree {
	node* root;
	int size;

	node* create_node(int e, node* parent) {
	    // TODO helper method
	    return nullptr;
	}

	public:
	node* left(node* n) {
		return n->left;
	}

	node* right(node* n) {
		return n->right;
	}

    // TODO add sibling method here
    node* sibling(node* n) {
        node* p = n->parent;
        if(!p) {
            return nullptr;
        }
        if(p->left == n) {
            return p->right;
        }
        return p->left;
    }

    // COPY your own add implementation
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