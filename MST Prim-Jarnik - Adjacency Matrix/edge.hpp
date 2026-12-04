// TODO implement struct edge

struct Edge {
    char o;
    char d;
    int wei;
    
    Edge(char orig, char dest, int weight) : o(orig), d(dest), wei(weight){}
};