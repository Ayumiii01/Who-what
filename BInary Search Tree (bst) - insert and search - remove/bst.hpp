#include "mybinarytree.hpp" // already implemented, though hidden

class BST {
	BinaryTree* tree;
	node* root;
	int size;

	public:
	BST() {
		size = 0;
		root = nullptr;
	    tree = new MyBinaryTree();
	}

	bool search(int num) { // TODO implement me
	    bool found = false;
	    if(tree->getRoot() == NULL) {
	        return false;
	    }
	    
	    node* curr = tree->getRoot();
	    while(curr != NULL && !found) {
	        if(curr->elem == num) {
	            found = true;
	            break;
	        } else if(curr->elem > num) {
	            curr = curr->left;
	        } else if(curr->elem < num) {
	            curr = curr->right;
	        }
	    }
	    
	    return found;
        
	}

	bool insert(int num) { // TODO implement me
	    node* n = new node();
	    n->elem = num;
	    if(tree->getRoot() == nullptr) {
	        tree->addRoot(num);
	        return true;
	    }
	    
	    node* curr = tree->getRoot();
	    node* trailCurr;
	    while(curr != nullptr) {
	        trailCurr = curr;
	        if(curr->elem == num) {
	            return false;
	        } else if(curr->elem > num) {
	            curr = curr->left;
	        } else {
	            curr = curr->right;
	        }
	    }
	    
	    if(trailCurr->elem > num) {
	        tree->addLeft(trailCurr, num);
	        return true;
	    } else {
	        tree->addRight(trailCurr, num);
	        return true;
	    }
	  
        return false;
	}
	
	// TODO implement remove method
    // You can add helper methods like what is done for insert and search
    bool remove(int num) {
        if(tree->getRoot() == nullptr) {
            return false;
        }
        node* curr = tree->getRoot();       
        while(curr != nullptr && curr->elem != num) {
            if(curr->elem > num) {
                curr = curr->left;
            } else {
                curr = curr->right;
            }
        }        
        if(curr == nullptr) {
            return false;
        }      
        if(curr->right == nullptr && curr->left == nullptr) {
            tree->remove(curr);
            /*node* par = curr->parent;
            if(par->left == curr) {
                par->left = nullptr;
            } else {
                par->right = nullptr;
            }         
            delete curr;*/
            return true;
        }       
        if((curr->right == nullptr && curr->left != nullptr) || (curr->left == nullptr && curr->right != nullptr)) {
            tree->remove(curr);
            /*node* par = curr->parent;
            if(par->left == curr) {
                par->left = nullptr;
            } else {
                par->right = nullptr;
            }            
            delete curr;*/
            return true;
        }        
       if(curr->right != nullptr && curr->left != nullptr) {
            node* suc = curr->right;
            
            while(suc->left != nullptr) {
                suc = suc->left;
            }           
            curr->elem = suc->elem;           
            tree->remove(suc);           
            return true;
        }
            
        return false;
    }
	
	int remove(node* n) {
    if(n == nullptr) {
        throw invalid_argument("Node does not exist");
    }

    int value = n->elem;
    // Case 1 and 2: Node has zero or one child
    if(n->left == nullptr || n->right == nullptr) {
        node* child;

        if(n->left != nullptr) {
            child = n->left;
        } else {
            child = n->right;
        }
        // If removing the root
        if(n == root) {
            root = child;
        } 
        // If removing a left child
        else if(n == n->parent->left) {
            n->parent->left = child;
        } 
        // If removing a right child
        else {
            n->parent->right = child;
        }
        if(child != nullptr) {
            child->parent = n->parent;
        }
    }
    // Case 3: Node has two children
    else {
        // Find the leftmost node in the right subtree
        node* suc = n->right;
        while(suc->left != nullptr) {
            suc = suc->left;
        }
        // Copy successor's value
        n->elem = suc->elem;
        // Remove the successor instead
        if(suc == suc->parent->left) {
            suc->parent->left = suc->right;
        } else {
            suc->parent->right = suc->right;
        }
        if(suc->right != nullptr) {
            suc->right->parent = suc->parent;
        }

        delete suc;
        size--;

        return value;
    }

    delete n;
    size--;

    return value;
}

	void print() { // DO NOT MODIFY
		tree->print();
	}
};