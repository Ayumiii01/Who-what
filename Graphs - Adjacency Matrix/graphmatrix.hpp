#include <cstdlib>
#include <iostream>
#include "graph.hpp"
using namespace std;

class GraphMatrix : public Graph {
    int matrix[10][10];
    char s_vertices[10];
    int num_vert;
    int s_edges[100];
    int num_edge;

    public:
    GraphMatrix() {
        num_vert = 0;
        num_edge = 0;
    }
    
    int getVertextIndex(char v) {
        for(int i = 0; i < num_vert; i++) {
            if(s_vertices[i] == v) {
                return i;
            }
        }
        
        return -1;
    }

    int numVertices() {
        return num_vert;
    }

    char* vertices() {
        return s_vertices;
    }

    int numEdges() {
        return num_edge;
    }

    int* edges() {
        return s_edges;
    }

    int getEdge(char u, char v) {
        int uid = getVertextIndex(u);
        int vid = getVertextIndex(v);
    
        if(uid == -1 || vid == -1) {
            return 0;
        }
    
        return matrix[uid][vid];
    }

    char* endVertices(int e)  {
        
        char *ret = new char[2];
        ret[0] = '-';
        ret[1] = '-';
        
        for(int i = 0; i < num_vert; i++) {
            for(int j = 0; j < num_vert; j++) {
                if(matrix[i][j] == e) {
                    ret[0] = s_vertices[i];
                    ret[1] = s_vertices[j];
                    return ret;
                }
            }
            
        }
        return ret;
    }

    char opposite(char v, int e)  {
        int opp = getVertextIndex(v);
        
        if(opp == -1) {
            return '-';
        }
        
        for(int i = 0; i < num_vert;i++) {
            if(matrix[opp][i] == e) {
                return s_vertices[i];
            }
            if(matrix[i][opp] == e) {
                return s_vertices[i];
            }
        }
        
        return '-';
    }

    int outDegree(char v)  {
        int idx = getVertextIndex(v);
        
        if(idx == -1) {
            return 0;
        }
        
        int res = 0;
        for(int i = 0; i < num_vert; i++) {
            if(matrix[idx][i] != 0) {
                res++;
            }
        }
        
        return res;
    }

    int inDegree(char v)  {
        int idx = getVertextIndex(v);
        
        if(idx == -1) {
            return 0;
        }
        
        int res = 0;
        for(int i = 0; i < num_vert; i++) {
            if(matrix[i][idx] != 0) {
                res++;
            }
        }
        
        return res;
    }

    int* outgoingEdges(char v) {
        int *j = new int[10];
    
        int idx = getVertextIndex(v);
    
        if(idx == -1) {
            return j;
        }
    
        int ctr = 0;
    
        for(int i = 0; i < num_vert; i++) {
            if(matrix[idx][i] != 0) {
                j[ctr++] = matrix[idx][i];
            }
        }
    
        return j;
    }

    int* incomingEdges(char v) {
        int *j = new int[10];
    
        int idx = getVertextIndex(v);
    
        if(idx == -1) {
            return j;
        }
    
        int ctr = 0;
    
        for(int i = 0; i < num_vert; i++) {
            if(matrix[i][idx] != 0) {
                j[ctr++] = matrix[i][idx];
            }
        }
    
        return j;
    }

    bool insertVertex(char x) {
        if(num_vert >= 10) {
            return false;
        }
    
        s_vertices[num_vert++] = x;
        return true;
    }

    bool insertEdge(char u, char v, int x) {
        int uInsert = getVertextIndex(u);
        int vInsert = getVertextIndex(v);
    
        if(uInsert == -1 || vInsert == -1 ||
           matrix[uInsert][vInsert] != 0 || num_edge >= 100) {
            return false;
        }
    
        matrix[uInsert][vInsert] = x;
        s_edges[num_edge++] = x;
    
        return true;
    }

    int removeVertex(char v) {
        int vInsert = getVertextIndex(v);
    
        if(vInsert == -1) {
            return 0;
        }
    
        int ctr = 0;
        // Remove all outgoing and incoming edges
        for(int i = 0; i < num_vert; i++) {
            if(matrix[vInsert][i] != 0) {
                removeEdge(matrix[vInsert][i]);
                ctr++;
            }
            else if(matrix[i][vInsert] != 0) {
                removeEdge(matrix[i][vInsert]);
                ctr++;
            }
        }
        // Shift matrix columns to the left
        for(int i = 0; i < num_vert; i++) {
            for(int j = vInsert; j < num_vert - 1; j++) {
                matrix[i][j] = matrix[i][j + 1];
            }
    
            matrix[i][num_vert - 1] = 0;
        }
        // Shift matrix rows upward
        for(int i = vInsert; i < num_vert - 1; i++) {
            for(int j = 0; j < num_vert; j++) {
                matrix[i][j] = matrix[i + 1][j];
            }
        }
        for(int j = 0; j < num_vert; j++) {
            matrix[num_vert - 1][j] = 0;
        }
        // Shift vertices
        for(int i = vInsert; i < num_vert - 1; i++) {
            s_vertices[i] = s_vertices[i + 1];
        }
    
        num_vert--;
        return ctr;
    }

    bool removeEdge(int e) {
        bool flag = false;
    
        for(int i = 0; i < num_vert; i++) {
            for(int j = 0; j < num_vert; j++) {
                if(matrix[i][j] == e) {
                    matrix[i][j] = 0;
                    flag = true;
                }
            }
        }
    
        if(!flag) {
            return false;
        }
    
        int eIndex = -1;
    
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i] == e) {
                eIndex = i;
                break;
            }
        }
    
        if(eIndex != -1) {
            for(int i = eIndex; i < num_edge - 1; i++) {
                s_edges[i] = s_edges[i + 1];
            }
    
            s_edges[num_edge - 1] = 0;
            num_edge--;
        }
    
        return true;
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