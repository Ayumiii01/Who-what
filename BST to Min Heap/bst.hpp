#include "mybinarytree.hpp"

class BST {
	BinaryTree* tree = new MyBinaryTree();
    int i = 0;

    void in_order(node* n, int* arr) {
        if(n == nullptr) {
            return;
        }
        
        in_order(n->left, arr);
        arr[i++] = n->elem;
        in_order(n->right, arr);
    }
    
    void pre_order(node* n, int* arr) {
        if(n == nullptr) {
            return;
        }
        
        n->elem = arr[i++];
        pre_order(n->left, arr);
        pre_order(n->right, arr);
    }
    
	public:
	// TODO convert bst to heap
	void convertToHeap() {
	   int arr[tree->getSize()];
	   i = 0;
	   in_order(tree->getRoot(), arr);
	   i =0;
	   pre_order(tree->getRoot(), arr);
	}

	// WARNING! Do not modify the codes below!
	bool search(int num) {
		return search_node(tree->getRoot(), num);
	}

	bool search_node(node* n, int num) {
		if (n == NULL) {
			return false;
		}
		if (n->elem == num) {
			return true;
		}
		if (num > n->elem) {
			return search_node(n->right, num);
		} else {
			return search_node(n->left, num);
		}
	}

	bool insert(int num) {
		node* n = tree->getRoot();
		if (n == NULL) {
			tree->addRoot(num);
		}
		return insert_node(n, num);
	}

	bool insert_node(node* n, int num) {
		if (n == NULL) {
			return false;
		}
		if (n->elem == num) {
			return false;
		}
		if (num > n->elem) {
			if (!n->right) {
				tree->addRight(n, num);
				return true;
			} else {
				return insert_node(n->right, num);
			}
		} else {
			if (!n->left) {
				tree->addLeft(n, num);
				return true;
			} else {
				return insert_node(n->left, num);
			}
		}
	}

    // IGNORE for now
    
	bool remove(int num) {
	    node* n = tree->getRoot();
	    // Find the node to remove
	    while(n != nullptr && n->elem != num) {
	        if(num > n->elem) {
	            n = n->right;
	        } else {
	            n = n->left;
	        }
	    }
	    // Node does not exist
	    if(n == nullptr) {
	        return false;
	    }
	    // CASE 1 and 2: No children or one child
	    if(n->left == nullptr || n->right == nullptr) {
	        tree->remove(n);
	        return true;
	    }
	    // CASE 3: Two children
	    node* suc = n->right;
	    // Find the smallest node in the right subtree
	    while(suc->left != nullptr) {
	        suc = suc->left;
	    }
	    // Copy successor's value
	    n->elem = suc->elem;
	    // Remove the successor
	    tree->remove(suc);
	    return true;
	}

	void print() {
		tree->print();
	}
};