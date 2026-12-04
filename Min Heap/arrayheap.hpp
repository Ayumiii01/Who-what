#include <iostream>
#include <cstdlib>
#include <cmath>
#include "minheap.hpp"
using namespace std;

class ArrayMinHeap : public MinHeap {
    int* array;
    int size;
    int capacity = 5;
    
    void grow() {
        capacity += ceil(capacity * 0.5);
        array = (int*) realloc(array, capacity * sizeof(int));
    }
    
    void swap(int p1, int p2) {
        int temp = array[p1];
        array[p1] = array[p2];
        array[p2] = temp;
    }
    
    int parent(int i) {
        return ceil(i/2.0) - 1;
    }

	int left(int i) {
        // TODO return the index of the left child of index i
        return i * 2 + 1;
	}

	int right(int i) {
        // TODO return the index of the right child of index i
        return left(i) + 1;
	}

    public:
    ArrayMinHeap() {
    	// TODO perform memory allocation for array with initial capacity 5
    	array = (int*) calloc(capacity, sizeof(array));
    	size = 0;
	}
    // TODO insert the num into the heap
	void insert(int num) {
        if(size + 1 > capacity) {
            grow();
        }
        
        array[size++] = num;
        int ind = size-1;
        while(ind > 0) {
            int par = parent(ind);
            if(array[ind] < array[par]) {
                swap(ind, par);
            }
            
            ind = par;
        }
	}
    // TODO remove the minimum value, -1 if empty
	int removeMin() {
		if(size == 0) {
		    return -1;
		}
		
		int min = array[0];
		array[0] = array[size-1];
		size--;
		
		int ind = 0;
		while(left(ind) < size) {
		    int child = left(ind);
		    if(right(ind) < size && array[right(ind)] < array[child]) {
		        child = right(ind);
		    }
		    if(array[child] < array[ind]) {
		        swap(ind, child);
		        ind = child;
		    } else {
		        break;
		    }
		    
		}
		
		if(capacity > 5 && size < capacity * 0.75) {
		    capacity = ceil(capacity * 0.8);
		    if(capacity < 5) {
		        capacity = 5;
		    }
		    
		    array = (int*) realloc(array, capacity * sizeof(int));
		}
		return min;
	}

    // DO NOT modify the code below
	void print() {
		if (size == 0) {
			cout << "EMPTY" << endl;
			return;
		}
			cout << "Size: " << size << "/" << capacity << endl;
			cout << "TREE: " << endl;
			print_tree("", 0, false);

		cout << "ARRAY: ";
		for (int i = 0; i < size; i++) {
			cout << array[i] << " ";
		}
		cout << endl;
	}

	void print_tree(string prefix, int n, bool isLeft) {
		cout << prefix;
        cout << (isLeft ? "+--L: " : "+--R: " );
        cout << array[n] << endl;
		if (left(n) < size) {
			print_tree(prefix + "|   ", left(n), true);
		}
		if (right(n) < size) {
			print_tree(prefix + "|   ", right(n), false);
		}
	}
};