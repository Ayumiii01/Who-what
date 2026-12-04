
#pragma once
#include <string>
using namespace std;

struct node {
    string elem;
    node* left;
    node* right;
    node* parent;
    // Evaluate expression
    int evaluate() {
        // If the node is a number
        if (elem != "+" && elem != "-" &&
            elem != "*" && elem != "/") {
            return stoi(elem);
        }
        // If the node is an operator
        int l = left->evaluate();
        int r = right->evaluate();

        switch (elem[0]) {
            case '+':
                return l + r;
            case '-':
                return l - r;
            case '*':
                return l * r;
            case '/':
                return l / r;
        }
        return 0;
    }
};
