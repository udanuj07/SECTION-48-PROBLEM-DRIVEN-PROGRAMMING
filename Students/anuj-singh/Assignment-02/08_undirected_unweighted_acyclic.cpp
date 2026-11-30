#include <iostream>
#include <string>
#include <vector>
using namespace std;

void show(int u, int parent, int depth, const vector<string> &name,
          const vector<vector<int>> &adj) {
    cout << string(depth * 2, ' ') << name[u] << "\n";
    for (int v : adj[u]) {
        if (v != parent) show(v, u, depth + 1, name, adj);
    }
}

int main() {
    vector<string> name = {"root", "home", "etc", "docs", "photos", "notes.txt"};
    int n = name.size();
    vector<vector<int>> adj(n);
    int edges = 0;

    auto link = [&](int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
        edges++;
    };

    link(0, 1);
    link(0, 2);
    link(1, 3);
    link(1, 4);
    link(3, 5);

    show(0, -1, 0, name, adj);
    cout << "Nodes: " << n << ", edges: " << edges << " (a tree has nodes - 1 edges)\n";
    return 0;
}
