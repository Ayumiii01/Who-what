#include <iostream>
#include <string>
#include "arraystack.hpp"
using namespace std;

int main() {
	Stack* stack = new ArrayStack();
    string input;
    
    do {
        cout << "Enter: ";
        cin >> input;
        int num;
        string a, b;
        switch(input[0]) {
            case '+':
            case '-':
            case '*':
            case '/':
                a = stack->pop();
                b = stack->pop();
                stack->push(input + " " + b + " " + a);
                break;
            case 'x':
                cout << "Prefix: " << stack->pop() << endl;
                break;
            default:
                stack->push(input);
                break;
        }
    } while(input != "x");

    
    return 0;
}