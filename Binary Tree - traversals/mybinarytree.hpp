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

    // TODO add remove method here
    int remove(node* n) {
        int res = n->elem;
        if(left(n) && right(n)) {
            throw logic_error("Cannot remove " + to_string(n->elem) + " for it has 2 children");
        }
        if(!left(n) && !right(n)) {
            if(n->parent) {
                node* par = n->parent;
                if(left(par) == n) {
                    par->left = nullptr;
                } else {
                    par->right = nullptr;
                }
            } else {
                root = nullptr;
            }
        } else {
            node* child;
            if(left(n)) {
                child = left(n);
            } else {
                child = right(n);
            }
            if(n->parent) {
                node* par = n->parent;
                if(left(par) == n) {
                    par->left = child;
                } else {
                    par->right = child;
                }
                child->parent = par;
            } else {
                root = child;
                child->parent = nullptr;
            }
        }
        size--;
        delete n;
        return res;
    }
    
    node* addRoot(int e) {
        if(root) {
            throw logic_error("Already has root");    
        }
        
        root = new node(e);
        size++;
		return root;
	}

	node* addLeft(node* p, int e) {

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
	/*node* addLeft(node* p, int e) {
	    return NULL;
	}
	node* addRight(node* p, int e) {
        return NULL;
	}
	node* addRoot(int e) {
        return NULL;
	}*/

    int getSize() {
        return size;
    }

	node* getRoot() {
		return root;
	}
};