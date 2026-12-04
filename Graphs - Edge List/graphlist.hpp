#include <cstdlib>
#include <iostream>
#include "graph.hpp"
#include "edge.hpp"
#include <stdexcept>
using namespace std;

class GraphList : public Graph {
    Edge** s_edges;
    int num_edge;
    char s_vertices[10];
    int num_vert;

    public:
    GraphList() {
        s_edges = (Edge**) malloc( 100 * sizeof(Edge*));
        num_vert = 0;
        num_edge = 0;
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
        int* edges = new int[num_edge];
        for(int i = 0; i < num_edge; i++) {
            edges[i] = s_edges[i]->getName();
        }
        return edges;
    }

    int getEdge(char u, char v)  {
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getOrigin() == u && s_edges[i]->getDestination() == v) {
                return s_edges[i]->getName();
            }
        }
        return 0;
    }

    char* endVertices(int e)  {
        char*ret = new char[2];
        ret[0] = '-';
        ret[1] = '-';
        int *outs, *ins;
        int ctr = 0;
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getName() == e) {
                ret[0] = s_edges[i]->getOrigin();
                ret[1] = s_edges[i]->getDestination();
            
                return ret;
            }
        }
        return ret;
    }

    char opposite(char v, int e)  {
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getName() == e) {
                
                if(s_edges[i]->getDestination() == v) {
                    return s_edges[i]->getOrigin();
                }
                
                if(s_edges[i]->getOrigin() == v) {
                    return s_edges[i]->getDestination();
                }
            }
        }
        return '-';
    }

    int outDegree(char v)  {
        int ctr = 0;
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getOrigin() == v) {
                ctr++;
            }
        }
        
        return ctr;
    }

    int inDegree(char v)  {
        int ctr = 0;
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getDestination() == v) {
                ctr++;
            }
        }
        
        return ctr;
    }

    int* outgoingEdges(char v) {
        int* out = new int[num_edge];
        int ctr = 0;
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getOrigin() == v) {
                out[ctr++] = s_edges[i]->getName();
            }
        }
        return out;
    }

    int* incomingEdges(char v) {
        int* in = new int[num_edge];
        int ctr = 0;
        for(int i = 0; i < num_edge; i++) {
            if(s_edges[i]->getDestination() == v) {
                in[ctr++] = s_edges[i]->getName();
            }
        }
        return in;
    }

    bool insertVertex(char x)  {
        s_vertices[num_vert++] = x;
        
        return true;
    }

    bool insertEdge(char u, char v, int x)  {
        s_edges[num_edge++] = new Edge(u, v, x);
        return true;
    }

    int removeVertex(char v) {
        int ctr = 0;
        for(int i = 0; i < num_edge;) {
            Edge* del = s_edges[i];
            if(s_edges[i]->getDestination() == v || s_edges[i]->getOrigin() == v) {
                delete del;
                
                for(int j = i; j < num_edge; j++) {
                    s_edges[j] = s_edges[j+1];
                }
                num_edge--;
                ctr++;
            } else {
                i++;
            }
        }
        
        for(int i = 0; i < num_vert; i++) {
            if(s_vertices[i] == v) {
                for(int k = i; k < num_vert; k++) {
                    s_vertices[k] = s_vertices[k+1];
                }
                num_vert--;
                break;
            }
        }
        
        return ctr;
    
    }

    bool removeEdge(int e)  {
        bool flag = false;
        for(int i = 0; i < num_edge; i++) {
            Edge* del = s_edges[i];
            if(s_edges[i]->getName() == e) {
                delete del;
                for(int k = i; k < num_edge; k++) {
                    s_edges[k] = s_edges[k + 1];
                }
                num_edge--;
                return true;
            }
        }
        
        return flag;
    }

    // DO NOT MODIFY
    void print() {
        cout << "Vertices: ";
        for (int i = 0; i < num_vert; i++) {
            cout << s_vertices[i] << " ";
        }
        cout << endl << "Edges: " << endl;
        for (int i = 0; i < num_edge; i++) {
            s_edges[i]->toString();
            cout << endl;
        }
    }
};