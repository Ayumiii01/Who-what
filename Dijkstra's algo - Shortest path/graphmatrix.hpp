#include <cstdlib>
#include <iostream>
#include "graph.hpp"
using namespace std;

class GraphMatrix : public Graph {
    int matrix[10][10];
    char s_vertices[100];
    int num_vert;
    int s_edges[100];
    int num_edge;

    bool insertVertex(char x)  {
        s_vertices[num_vert] = x;
        num_vert++;
        return true;
    }

    bool insertEdge(char u, char v, int x)  {
        int u_ind = 0, v_ind = 0;
        for (int i = 0; i < num_vert; i++) {
            if (u == s_vertices[i]) {
                u_ind = i;
            }
            if (v == s_vertices[i]) {
                v_ind = i;
            }
        }
        if (matrix[u_ind][v_ind] != 0) {
            cout << "Not null" << endl;
            return false;
        }
        matrix[u_ind][v_ind] = x;
        matrix[v_ind][u_ind] = x;
        s_edges[num_edge] = x;
        num_edge++;
        return true;
    }
    
    int get_index(char c) {
        for(int i = 0; i < num_vert; i++) {
            if(c == s_vertices[i]) {
                return i;
            }
        }
    }

    int distance(char u, char v) {
        int u_ind = get_index(u);
        int v_ind = get_index(v);
        
        int const INF = 1000000;
        
        if(u_ind == -1 || v_ind == -1) {
            return -1;
        }
        
        int* list = new int[num_vert];
        for(int i =0; i < num_vert; i++) {
            if(i == u_ind) {
                list[i] = 0;
            } else {
                list[i] = INF;
            }
        }
        
        bool* fin = new bool[num_vert];
        for(int i = 0; i < num_vert; i++) {
            fin[i] = false;
        }
        
        int curr = u_ind;
        
        for(int count = 0; count < num_vert; count++) {
            fin[curr] = true;
            
            for(int i = 0; i < num_vert; i++) {
                if(matrix[curr][i] != 0 && !fin[i] && list[curr] + matrix[curr][i] < list[i]) {
                    list[i] = list[curr] + matrix[curr][i];
                }
            }
                   
            int nxt = -1;
            
            for(int i = 0; i < num_vert; i++) {
                if(!fin[i] && (nxt == -1 || list[i] < list[nxt])) {
                    nxt = i;
                }
            }
            
            if(nxt == -1 || list[nxt] == INF) {
                break;
            }
            
            curr = nxt;
        }
        
        int result = list[v_ind];
        
        if(result == INF) {
            return -1;
        }
        delete[] list;
        delete[] fin;
        return result;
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