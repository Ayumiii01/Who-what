
#pragma once
#include <iostream>
#include <string>
#include "stack.hpp"
using namespace std;

class ArrayStack : public Stack {
private:
    string data[100];
    int capacity;
    int count;

public:
    ArrayStack() {
        capacity = 100;
        count = 0;
    }

    void push(string e) {
        if (count == capacity) {
            throw runtime_error("Stack is full");
        }

        data[count] = e;
        count++;
    }

    string pop() {
        if (isEmpty()) {
            throw runtime_error("Stack is empty");
        }

        count--;
        return data[count];
    }

    string top() {
        if (isEmpty()) {
            throw runtime_error("Stack is empty");
        }

        return data[count - 1];
    }

    int size() {
        return count;
    }

    bool isEmpty() {
        return count == 0;
    }

    void print() {
        for (int i = count - 1; i >= 0; i--) {
            cout << data[i] << endl;
        }
    }
};
