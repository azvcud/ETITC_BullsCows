#include "Graph_Matching_BullsCows_Strategy.h"

int graph_matching_count_bulls(const int guess[], const int secret[], const int size) {  
    const Node* left_node;
    const Node* right_node;

    Graph* bulls_cows_graph = create_full_graph(guess, secret, size);
    unsigned int bulls = 0;


    for(int i = 0; i < size; i++) {
        left_node = bulls_cows_graph -> adjacencyList[i];
        right_node = bulls_cows_graph -> adjacencyList[i + size];

        if(left_node -> value == right_node -> value) { bulls++; }
    }

    clear_graph(bulls_cows_graph);
    free(bulls_cows_graph);

    return (int)bulls;
}

/*
This function assumes a bipartite graph where the first 'size' nodes in the adjacency list corresponds to the
left set of nodes akin to the guess, and the last 'size' elements corresponds to the right set of nodes akin 
to the secret.
*/
int graph_matching_count_cows(const int guess[], const int secret[], const int size) {
    const Node* left_node;
    const Node* right_node;
    int matching[size]; 
    bool visited[size];

    Graph* bulls_cows_graph = create_full_graph(guess, secret, size);
    unsigned int cows = 0;

    for(int i = 0; i < size; i++) { matching[i] = -1; }

    for(int i = 0; i < size; i++) {
        left_node = bulls_cows_graph -> adjacencyList[i];
        right_node = bulls_cows_graph -> adjacencyList[i + size];
        
        if(left_node -> value != right_node -> value) {
            for(int j = 0; j < size ; j++) { visited[j] = false; }
            if(dfs(bulls_cows_graph, i, visited, matching, size)) { cows++; }
        }
    }

    clear_graph(bulls_cows_graph);
    free(bulls_cows_graph);

    return (int)cows;
}

/*
This DFS is a modification version used for Kuhn's Algorithm to find maximum bipartite matching.
Left and right bull nodes are ignored to ensure correct maximum matching for counting cows.

To reduce memory usage, the 'visited' and 'matching' arrays are of size 'size' instead of 'size * 2'.
Thus, indices for right set of nodes are shifted by '-size'.

This is possible because no data for the left set of nodes is updated.
*/
bool dfs(const Graph* graph, const int left_index_node, bool visited[], int matching[], const int size) {
    for(Node* right_adjacent_node = graph -> adjacencyList[left_index_node] -> next; 
        right_adjacent_node != NULL; 
        right_adjacent_node = right_adjacent_node -> next) 
    {
        int j = right_adjacent_node -> index;

        if(graph -> adjacencyList[j - size] -> value == graph -> adjacencyList[j] -> value)
        { continue; }

        if(!visited[j - size])
        {
            visited[j - size] = true;

            if(matching[j - size] == -1 || dfs(graph, matching[j - size], visited, matching, size)) {
                matching[j - size] = left_index_node;
                return true;
            }
        }
    }

    return false;
}

/*
The nodes of the bipartite graph are ordered such that the first 'size' nodes in the adjacency list corresponds 
to the left set of nodes akin to the guess, and the last 'size' elements corresponds to the right set of nodes 
akin to the secret.
*/
Graph* create_full_graph(const int guess[], const int secret[], const int size) {
    Graph* graph = create_graph(size * 2, false);

    if(graph == NULL) { return NULL; }

    for(int i = 0; i < size; i++) {
        Node* aux = create_node(guess[i]);

        if(!add_node(graph, aux)) { 
            if(aux != NULL) { free(aux); }
            return NULL; 
        }
    }

    for(int i = 0; i < size; i++) {
        Node* aux = create_node(secret[i]);

        if(!add_node(graph, aux)) { 
            if(aux != NULL) { free(aux); }
            return NULL; 
        }
    }

    for(int i = 0; i < size; i++) {
        for(int j = 0; j < size; j++) { if(guess[i] == secret[j]) { 
            add_edge(graph, graph -> adjacencyList[i], graph -> adjacencyList[j + size]);
        }}
    }

    return graph;
}


Graph* create_graph(const int num_nodes, const bool isDirected) {
    Graph* graph = (Graph*)malloc(sizeof(Graph));

    if(graph == NULL) { return NULL; }

    graph -> isDirected = isDirected;
    graph -> num_nodes = num_nodes;
    graph -> adjacencyList = (Node**)malloc((unsigned long int)num_nodes * sizeof(Node*));

    if(graph -> adjacencyList == NULL) {
        free(graph);
        return NULL;
    }

    for(int i = 0; i < num_nodes; i++) { graph -> adjacencyList[i] = NULL; }

    return graph;
}

Node* create_node(const int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));

    if(new_node == NULL) { return NULL; }

    new_node -> value = value;
    new_node -> index = -1;
    new_node -> next = NULL;

    return new_node;
}

/*
add_node is a bool function which gives information to the caller
as if the node was added, avoiding potential memory leaks.
*/
bool add_node(const Graph* graph, Node* node) {
    int i = 0;

    if(graph == NULL) { return false; }
    if(node == NULL) { return false; }

    while(i < graph -> num_nodes && graph -> adjacencyList[i] != NULL) { i++; }
    if(i == graph -> num_nodes) { return false; } //Graph is full

    node -> index = i;
    graph -> adjacencyList[i] = node;

    return true;
}

void add_edge(const Graph* graph, const Node* from, const Node* to) {
    Node* from_aux;

    int i = 0;
    int j = 0;

    if(graph == NULL) { return; }
    if(from == NULL) { return; }
    if(to == NULL) { return; }

    while(i < graph -> num_nodes && graph -> adjacencyList[i] != from) { i++; }
    if(i == graph -> num_nodes) { return; } //Not found

    from_aux = graph -> adjacencyList[i];

    while(from_aux -> next != NULL) { from_aux = from_aux -> next; }

    from_aux -> next = create_node(to -> value);
    from_aux -> next -> index = to -> index;

    if(!graph -> isDirected) {
        Node* to_aux;

        while(j < graph -> num_nodes && graph -> adjacencyList[j] != to) { j++; }
        if(j == graph -> num_nodes) { return; } //Not found

        to_aux = graph -> adjacencyList[j];

        while(to_aux -> next != NULL) { to_aux = to_aux -> next; }
        
        to_aux -> next = create_node(from -> value);
        to_aux -> next -> index = from -> index;
    }
}

void clear_graph(const Graph* graph) {
    for(int i = 0; i < graph -> num_nodes; i++) {
        Node* current_node = graph -> adjacencyList[i];

        while (current_node != NULL) {
            Node* temp = current_node;
            current_node = current_node -> next;
            free(temp);
        }
    }

    free(graph -> adjacencyList);
}