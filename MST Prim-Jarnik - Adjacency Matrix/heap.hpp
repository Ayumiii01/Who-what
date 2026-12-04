#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include "edge.hpp"

class Heap {
    Edge** array;
    int cap;
    int size;

    int parent(int i) {
        return (i - 1) / 2;
    }

    int left(int i) {
        return 2 * i + 1;
    }

    int right(int i) {
        return 2 * i + 2;
    }

    void swap(int i, int j) {
        Edge* temp = array[i];
        array[i] = array[j];
        array[j] = temp;
    }

public:
    Heap() {
        cap = 5;
        size = 0;
        array = (Edge**) malloc(sizeof(Edge*) * cap);
    }

    ~Heap() {
        for (int i = 0; i < size; i++) {
            delete array[i];
        }
        free(array);
    }

    bool isEmpty() {
        return size == 0;
    }

    void insert(Edge* e) {
        if (size == cap) {
            cap *= 2;
            array = (Edge**) realloc(array, sizeof(Edge*) * cap);
        }

        array[size] = e;
        int curr = size;
        size++;

        while (curr > 0) {
            int par = parent(curr);

            if (array[par]->wei > array[curr]->wei) {
                swap(par, curr);
                curr = par;
            } else {
                break;
            }
        }
    }

    Edge* removeMin() {
        if (isEmpty()) {
            throw std::logic_error("Heap is empty");
        }

        Edge* ret = array[0];

        size--;

        if (size == 0) {
            return ret;
        }

        array[0] = array[size];

        int curr = 0;

        while (left(curr) < size) {
            int smallest = left(curr);

            if (right(curr) < size &&
                array[right(curr)]->wei < array[smallest]->wei) {
                smallest = right(curr);
            }

            if (array[curr]->wei > array[smallest]->wei) {
                swap(curr, smallest);
                curr = smallest;
            } else {
                break;
            }
        }

        return ret;
    }
};

 // TODO implement min-heap of edges

// #include <iostream>
// #include "edge.hpp"


// class Heap {
//     Edge** array;
//     int cap;
//     int size;
//     int parent(int i) {return (i-1) / 2;}
//     int left(int i) {
//         return 2*i + 1;
//     }
//     int right(int i) {
//         return left(i) + 1;
//     }
//     void swap(int i, int j) {
//         Edge* tmp = array[i];
//         array[i] = array[j];
//         array[j] = tmp;
//     }
    
//     public:
//     Heap() {
//         cap = 5;
//         array = (Edge**) malloc(sizeof(Edge*) * cap);
//         size = 0;
//     }
    
//     bool isEmpty() {
//         return size == 0;
//     }
    
//     void insert(Edge* e) {
//         if(size == cap) {
//             cap*=1.5;
//             array = (Edge**) realloc(array, sizeof(Edge**) * cap);
//         }
        
//         array[size++] = e;
//         int curr = size - 1;
//         while(curr > 0) {
//             int par = parent(curr);
//             if(array[par]->wei > e->wei) {
//                 swap(par, curr);
//                 curr = par;
//             } else {
//                 break;
//             }
//         }
//     }
// }