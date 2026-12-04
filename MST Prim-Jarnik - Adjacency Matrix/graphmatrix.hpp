#include <iostream>
#include <cstdlib>
#include <stdexcept>
#include "graph.hpp"
#include "heap.hpp"

using namespace std;

class GraphMatrix : public Graph {
    int matrix[10][10];
    char s_vertices[100];
    int num_vert;
    int num_edge;

    int get_index(char c) {
        for (int i = 0; i < num_vert; i++) {
            if (c == s_vertices[i]) {
                return i;
            }
        }
        return -1;
    }

public:
    GraphMatrix() {
        num_vert = 0;
        num_edge = 0;

        for (int i = 0; i < 10; i++) {
            for (int j = 0; j < 10; j++) {
                matrix[i][j] = 0;
            }
        }
    }

    bool insertVertex(char x) {
        if (num_vert >= 10 || get_index(x) != -1) {
            return false;
        }

        s_vertices[num_vert] = x;
        num_vert++;

        return true;
    }

    bool insertEdge(char u, char v, int x) {
        int u_ind = get_index(u);
        int v_ind = get_index(v);

        if (u_ind == -1 || v_ind == -1 || u_ind == v_ind || x == 0) {
            return false;
        }

        if (matrix[u_ind][v_ind] != 0) {
            cout << "Edge already exists" << endl;
            return false;
        }

        matrix[u_ind][v_ind] = x;
        matrix[v_ind][u_ind] = x;

        num_edge++;

        return true;
    }

    int prim_jarnik(char v) {
        int start = get_index(v);

        if (start == -1) {
            throw logic_error("Starting vertex does not exist");
        }

        Heap* heap = new Heap();

        int total = 0;
        int visited = 0;

        bool* cloud = (bool*) calloc(num_vert, sizeof(bool));

        cloud[start] = true;
        visited++;
        // Insert all edges connected to the starting vertex
        for (int i = 0; i < num_vert; i++) {
            if (!cloud[i] && matrix[start][i] != 0) {
                heap->insert(
                    new Edge(v, s_vertices[i], matrix[start][i])
                );
            }
        }
        // Continue until all reachable vertices are visited
        while (!heap->isEmpty() && visited < num_vert) {

            Edge* nxt = heap->removeMin();

            int dest = get_index(nxt->d);
            // Skip if destination is already visited
            if (cloud[dest]) {
                delete nxt;
                continue;
            }

            cout << "(" << nxt->o << "," << nxt->d
                 << ") = " << nxt->wei << endl;

            total += nxt->wei;
            // Visit the new vertex
            cloud[dest] = true;
            visited++;

            char curr = nxt->d;

            delete nxt;

            int curr_ind = get_index(curr);
           // Insert edges connected to the new vertex
            for (int i = 0; i < num_vert; i++) {
                if (!cloud[i] && matrix[curr_ind][i] != 0) {
                    heap->insert(
                        new Edge(curr, s_vertices[i], matrix[curr_ind][i])
                    );
                }
            }
        }
        // if (visited < num_vert) {
        //     cout << "Warning: Graph is disconnected." << endl;
        // }
        delete[] cloud;
        delete heap;

        return total;
    }

    void print() {
        cout << "\t";
        for (int i = 0; i < num_vert; i++) {
            cout << s_vertices[i] << "\t";
        }
        cout << endl;

        for (int i = 0; i < num_vert; i++) {
            cout << s_vertices[i] << "\t";

            for (int j = 0; j < num_vert; j++) {
                if (matrix[i][j] != 0) {
                    cout << matrix[i][j];
                }

                cout << "\t";
            }

            cout << endl;
        }
    }
};


// #include <cstdlib>
// #include <iostream>
// #include <stdexcept>
// #include "graph.hpp"
// #include "heap.hpp"
// using namespace std;

// class GraphMatrix : public Graph { 
//     int matrix[10][10];
//     char s_vertices[100];
//     int num_vert;
//     int s_edges[100];
//     int num_edge;

//     bool insertVertex(char x)  {
//         s_vertices[num_vert] = x;
//         num_vert++;
//         return true;
//     }

//     bool insertEdge(char u, char v, int x)  {
//         int u_ind = 0, v_ind = 0;
//         for (int i = 0; i < num_vert; i++) {
//             if (u == s_vertices[i]) {
//                 u_ind = i;
//             }
//             if (v == s_vertices[i]) {
//                 v_ind = i;
//             }
//         }
//         if (matrix[u_ind][v_ind] != 0) {
//             cout << "Not null" << endl;
//             return false;
//         }
//         matrix[u_ind][v_ind] = x;
//         matrix[v_ind][u_ind] = x;
//         s_edges[num_edge] = x;
//         num_edge++;
//         return true;
//     }
    
//     int get_index(char c) {
//         for(int i = 0; i < num_vert; i++) {
//             if(c == s_vertices[i]) {
//                 return i;
//             }
//         }
//     }
    
//     Edge* removeMin() {
//         if(isEmpty()) {
//             throw logic_error("Heap is empty");
//         }
        
//         Edge* ret - arr[0];
        
//         array[0] = array[--size];
//         int curr = 0;
//         while(left(curr) < Size) {
//             if(right(curr) < size) {
//                 int r = right(curr);
//                 if(array[l]->wei <= array[r]->wei && array[l]->wei < array[curr]->wei) {
//                     swap(l, curr);
//                     curr = l;
//                 } else if(array[r]->wei < array[l]) {
                    
//                 }
//             }
//         }
//     }

//     // TODO override and implement prim_jarnik
//     int prim_jarnik(char v) {
//         Heap* heap = new Heap();
//         int total = 0;
//         bool* cloud = (bool*) calloc(num_veert, sizeof(bool));
        
//         do {
//             int curr = get_index(v);
//             cloud[curr] = true;
//             for(int i = 0; i < num_vert; i++) {
//                 if(!cloud[i] && matrix[curr][i] != 0) {
//                     heap->insert(new Edge(v, s_vertices[i], matrix[curr][i]))
//                 }
//             }
//             try {
//                 Edge* nxt = heap ->removeMin();
//                 while(cloud[get_index(next->d)]) {
//                     nxt = heap->removeMin();
//                 }
//                 cout << "(" << nxt->o << "," << nxt->d << ") = " << nxt->wei << endl;
//                 v = nxt->d;
//                 total += nxt->wei;
//             } catch(exception& e) {
//                 break
//             }
//         } while(true);
//         return total;
//     }

//     void print() {
//         cout << "\t";
//         for (int i = 0; i < num_vert; i++) {
//             cout << s_vertices[i] << "\t";
//         }
//         cout << endl;
//         for (int i = 0; i < num_vert; i++) {
//             cout << s_vertices[i] << "\t";
//             for (int j = 0; j < num_vert; j++) {
//                 if (matrix[i][j] != 0) {
//                     cout << matrix[i][j];
//                 }
//                 cout << "\t";
//             }
//             cout << endl;
//         }
//     }
// };