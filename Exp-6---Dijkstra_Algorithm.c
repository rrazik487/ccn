#include <stdio.h>
#include <limits.h>
#include <stdbool.h>
#define MAX 20 // maximum allowed nodes
// Function to find vertex with minimum distance
int minDistance(int dist[], bool sptSet[], int n) {
int min = INT_MAX;
int v;
int min_index = -1;
for ( v = 0; v < n; v++) {
if (!sptSet[v] && dist[v] <= min) {
min = dist[v];
min_index = v;
}
}
return min_index;
}
// Function to print result
void printSolution(int dist[], int n) {
printf("\nVertex \t Distance from Source\n");
int i;
for (i = 0; i < n; i++)
printf("%d \t\t %d\n", i, dist[i]);
}
// Dijkstra Algorithm
void dijkstra(int graph[MAX][MAX], int n, int src) {
int dist[MAX];
bool sptSet[MAX];
int i;
for ( i = 0; i < n; i++) {
dist[i] = INT_MAX;
sptSet[i] = false;
}
dist[src] = 0;
int count;
for ( count = 0; count < n - 1; count++) {
int u = minDistance(dist, sptSet, n);
if (u == -1)
break;
sptSet[u] = true;
int v;
for ( v = 0; v < n; v++) {
if (!sptSet[v] &&
graph[u][v] != 0 &&
dist[u] != INT_MAX &&
dist[u] + graph[u][v] < dist[v]) {
dist[v] = dist[u] + graph[u][v];
}
}
}
printSolution(dist, n);
}
// Main Function
int main() {
int graph[MAX][MAX];
int n, source;
printf("Enter number of nodes: ");
scanf("%d", &n);
if (n > MAX) {
printf("Maximum allowed nodes is %d\n", MAX);
return 0;
}
printf("Enter the adjacency matrix (%dx%d):\n", n, n);
int i,j;
for ( i = 0; i < n; i++) {
for ( j = 0; j < n; j++) {
scanf("%d", &graph[i][j]);
}
}
printf("Enter the source vertex (0 to %d): ", n - 1);
scanf("%d", &source);
dijkstra(graph, n, source);
return 0;
}
