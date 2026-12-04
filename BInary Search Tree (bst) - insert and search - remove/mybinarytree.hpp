
#include <iostream>
#include <stdexcept>
#include "binarytree.hpp"
using namespace std;

class MyBinaryTree : public BinaryTree {
    private:
        node* root;
        int size;

        void printNode(node* n, string indent, bool isLeft) {
		    if(n == nullptr) {
		        return;
		    }
		
		    cout << indent;
		
		    if(isLeft) {
		        cout << "+--L: ";
		        indent += "|   ";
		    } else {
		        cout << "+--R: ";
		        indent += "    ";
		    }
		
		    cout << n->elem << endl;
		
		    printNode(n->left, indent, true);
		    printNode(n->right, indent, false);
		}

    public:
        MyBinaryTree() {
            root = nullptr;
            size = 0;
        }

        node* left(node* p) {
            return p->left;
        }

        node* right(node* p) {
            return p->right;
        }

        node* addRoot(int e) {
            if(root != nullptr) {
                throw invalid_argument("Root already exists");
            }

            root = new node{e, nullptr, nullptr, nullptr};
            size++;
            return root;
        }

        node* addLeft(node* p, int e) {
            if(p == nullptr || p->left != nullptr) {
                throw invalid_argument("Cannot add left child");
            }

            p->left = new node{e, nullptr, nullptr, p};
            size++;
            return p->left;
        }

        node* addRight(node* p, int e) {
            if(p == nullptr || p->right != nullptr) {
                throw invalid_argument("Cannot add right child");
            }

            p->right = new node{e, nullptr, nullptr, p};
            size++;
            return p->right;
        }

        int remove(node* n) {
            if(n == nullptr) {
                throw invalid_argument("Node does not exist");
            }

            int value = n->elem;
            node* child = (n->right != nullptr) ? n->right : n->left;

            if(child != nullptr) {
                child->parent = n->parent;
            }

            if(n == root) {
                root = child;
            } else if(n == n->parent->left) {
                n->parent->left = child;
            } else {
                n->parent->right = child;
            }

            delete n;
			size--;
            return value;
        }

        node* getRoot() {
            return root;
        }

        void print() {
		    cout << "Size: " << size << endl;
		
		    if(root == nullptr) {
		        cout << "EMPTY" << endl;
		        return;
		    }
		
		    printNode(root, "", false);
		}

        node* sibling(node* n) {
            if(n == nullptr || n == root) {
                return nullptr;
            }

            if(n == n->parent->left) {
                return n->parent->right;
            }

            return n->parent->left;
        }
};
