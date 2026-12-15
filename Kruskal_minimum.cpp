
#include <iostream>
#include <algorithm>
using namespace std;

struct Edge
{
    int u, v, w;
};

int parent[100];

int find(int x)
{
    if(parent[x] == x)
        return x;

    return parent[x] = find(parent[x]);
}

void unite(int x, int y)
{
    parent[find(x)] = find(y);
}

int main()
{
    int n, e;
    Edge edge[100];

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    cout << "Enter edges (u v weight):\n";

    for(int i = 0; i < e; i++)
    {
        cin >> edge[i].u
            >> edge[i].v
            >> edge[i].w;
    }

    for(int i = 0; i < n; i++)
        parent[i] = i;

    sort(edge, edge + e,
         [](Edge a, Edge b)
         {
             return a.w < b.w;
         });

    int total = 0, count = 0;

    cout << "\nMinimum Spanning Tree:\n";

    for(int i = 0; i < e && count < n - 1; i++)
    {
        int u = edge[i].u;
        int v = edge[i].v;

        if(find(u) != find(v))
        {
            unite(u, v);

            cout << u << " - " << v
                 << " : " << edge[i].w << endl;

            total += edge[i].w;
            count++;
        }
    }

    if(count != n - 1)
        cout << "Graph is disconnected\n";
    else
        cout << "\nTotal Minimum Cost: " << total;

    return 0;
}
