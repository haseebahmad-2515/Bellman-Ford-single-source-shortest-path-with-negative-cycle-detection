//Bellman-Ford Algorithm is a graph search algorithm that computes the shortest paths from a single source vertex to all other vertices in a weighted graph. It can handle graphs with negative weight edges, making it more versatile than Dijkstra's algorithm, which cannot handle negative weights.
#include <iostream>
#include <climits>
using namespace std;

#define N 6
#define INF INT_MAX

void bellmanFord(int graph[N + 1][N + 1], int src)
{
    int dist[N + 1];

    for (int i = 1; i <= N; i++)
        dist[i] = INF;
    dist[src] = 0;

    // V - 1 passes: relax every edge (u, v)
    for (int pass = 1; pass <= N - 1; pass++)
    {
        for (int u = 1; u <= N; u++)
        {
            if (dist[u] == INF) continue;

            for (int v = 1; v <= N; v++)
            {
                if (graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v])
                    dist[v] = dist[u] + graph[u][v];
            }
        }
    }

    // extra pass: if any edge still relaxes, there is a negative cycle
    bool negCycle = false;
    for (int u = 1; u <= N; u++)
    {
        if (dist[u] == INF) continue;

        for (int v = 1; v <= N; v++)
        {
            if (graph[u][v] != 0 && dist[u] + graph[u][v] < dist[v])
                negCycle = true;
        }
    }

    if (negCycle)
    {
        cout << "Negative cycle found\n";
        return;
    }

    cout << "Shortest distances from source " << src << ":\n";

    for (int i = 1; i <= N; i++)
    {
        cout << src << " to " << i << " = ";

        if (dist[i] == INF)
            cout << "INF";
        else
            cout << dist[i];

        cout << endl;
    }
}

int main()
{
    int graph[N + 1][N + 1] = {0};

    graph[1][2] = 50;
    graph[1][3] = 45;
    graph[1][4] = 10;
    graph[2][3] = 10;
    graph[2][4] = 15;
    graph[3][5] = 30;
    graph[4][1] = 10;
    graph[4][5] = 15;
    graph[5][2] = 20;
    graph[5][3] = 35;
    graph[6][5] = 3;

    bellmanFord(graph, 1);

    return 0;
}