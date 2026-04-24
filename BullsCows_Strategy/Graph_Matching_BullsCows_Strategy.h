#ifndef GRAPH_MATCHING_BULLSCOWS_STRATEGY_H
#define GRAPH_MATCHING_BULLSCOWS_STRATEGY_H

#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int value;
    int index;
    struct Node* next;
} Node;

typedef struct Graph {
    int num_nodes;
    Node** adjacencyList;
    bool isDirected;
} Graph;

int graph_matching_count_bulls(const int guess[], const int secret[], const int size);
int graph_matching_count_cows(const int guess[], const int secret[], const int size);
bool dfs(const Graph* graph, const int left_index_node, bool visited[], int matching[], const int size);
Graph* create_full_graph(const int guess[], const int secret[], const int size);
Graph* create_graph(const int num_nodes, const bool isDirected);
Node* create_node(const int value);
bool add_node(const Graph* graph, Node* node);
void add_edge(const Graph* graph, const Node* from, const Node* to);
void clear_graph(const Graph* graph);

#endif