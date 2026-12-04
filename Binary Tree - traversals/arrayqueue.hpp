
#pragma once
#include <iostream>
#include "queue.hpp"
using namespace std;

class ArrayQueue : public Queue {
private:
    node* data[100];
    int capacity;
    int front;
    int rear;
    int count;

public:
    ArrayQueue() {
        capacity = 100;
        front = 0;
        rear = -1;
        count = 0;
    }

    void enqueue(node* n) {
        if (count == capacity) {
            throw runtime_error("Queue is full");
        }

        rear = (rear + 1) % capacity;
        data[rear] = n;
        count++;
    }

    node* dequeue() {
        if (isEmpty()) {
            throw runtime_error("Queue is empty");
        }

        node* temp = data[front];
        front = (front + 1) % capacity;
        count--;

        return temp;
    }

    node* first() {
        if (isEmpty()) {
            throw runtime_error("Queue is empty");
        }

        return data[front];
    }

    int size() {
        return count;
    }

    bool isEmpty() {
        return count == 0;
    }

    void print() {
        for (int i = 0; i < count; i++) {
            int index = (front + i) % capacity;
            cout << data[index]->elem << " ";
        }
        cout << endl;
    }
};
