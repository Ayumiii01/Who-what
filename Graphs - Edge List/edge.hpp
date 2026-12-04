#include <cstdlib>
#include <iostream>
using namespace std;

class Edge {
    private:
    int name;
    char origin;
    char destination;

    public:
    // ADD more methods as necessary
        Edge(char o, char d, int n) {
            name = n;
            origin = o;
            destination = d;
        }
    
        void toString() {
            cout << name << " | (" << origin << " -> " << destination << ")";
        }
        
        int getName() {
            return name;
        }
        
        char getOrigin() {
            return origin;
        }
        
        char getDestination() {
            return destination;
        }
};