#include "node.hpp"
#include "arrayqueue.hpp"
class BinaryTree {
	
	void print_node(string prefix, node* n, bool isLeft) {
		cout << prefix;
        cout << (isLeft ? "+--L: " : "+--R: " );
        cout << n->elem << endl;
		if (n->left) {
			print_node(prefix + "|   ", n->left, true);
		}
		if (n->right) {
			print_node(prefix + "|   ", n->right, false);
		}
	}

    bool check_parent(node* curr, node* par) {
        if (!curr) {
            return true;
        }
        if (curr->parent != par) {
            if (!curr->parent && par) {
                cout << "Illegal parent of " << curr->elem << ": NULL -- must be " << par->elem << endl;
            } else if (!par && curr->parent) {
                cout << "Illegal parent of " << curr->elem << ": " << curr->parent->elem << " -- must be NULL" << endl;
            } else {
                cout << "Illegal parent of " << curr->elem << ": " << curr->parent->elem << " -- must be " << par->elem << endl;
            }
            return false;
        }
        return check_parent(curr->left, curr) && check_parent(curr->right, curr);
    }
	public:
	virtual node* left(node*) = 0;
	virtual node* right(node*) = 0;
	virtual node* addRoot(int e) = 0;
	virtual node* addLeft(node* p, int e) = 0;
	virtual node* addRight(node* p, int e) = 0;
	virtual node* getRoot() = 0;
	
	void print() {
	//	cout << "Size: " << getSize() << endl;
		if (!getRoot()) {
			cout << "EMPTY" << endl;
			return;
		}
		node* curr = getRoot();
		print_node("", getRoot(), false);
        cout << "Status: " << check_parent(getRoot(), NULL) << endl;
	}

	// TODO traversals using the above virtual methods already implemented, though hidden
	// PREORDER (VLR)
    void preorder() {
        pre_traverse(getRoot());
    }

    void pre_traverse(node* n) {
        if (n == nullptr) {
            return;
        }

        cout << n->elem << " ";
        pre_traverse(left(n));
        pre_traverse(right(n));
    }

    // INORDER (LVR)
    void inorder() {
        in_traverse(getRoot());
    }

    void in_traverse(node* n) {
        if (n == nullptr) {
            return;
        }

        in_traverse(left(n));
        cout << n->elem << " ";
        in_traverse(right(n));
    }

    // POSTORDER (LRV)
    void postorder() {
        post_traverse(getRoot());
    }

    void post_traverse(node* n) {
        if (n == nullptr) {
            return;
        }

        post_traverse(left(n));
        post_traverse(right(n));
        cout << n->elem << " ";
    }

    // BREADTH-FIRST
    void breadthfirst() {
        Queue* queue = new ArrayQueue();

        node* root = getRoot();

        if (root == nullptr) {
            delete queue;
            return;
        }

        queue->enqueue(root);

        while (!queue->isEmpty()) {
            node* current = queue->dequeue();

            cout << current->elem << " ";

            if (left(current) != nullptr) {
                queue->enqueue(left(current));
            }

            if (right(current) != nullptr) {
                queue->enqueue(right(current));
            }
        }

        delete queue;
    }
};