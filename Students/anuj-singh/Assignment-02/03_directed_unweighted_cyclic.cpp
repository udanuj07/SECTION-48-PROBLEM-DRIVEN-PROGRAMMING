#include <iostream>
#include <vector>
using namespace std;

bool hasCycle(int u, const vector<vector<int>> &adj, vector<int> &color) {
    color[u] = 1;
    for (int v : adj[u]) {
        if (color[v] == 1) return true;
        if (color[v] == 0 && hasCycle(v, adj, color)) return true;
    }
    color[u] = 2;
    return false;
}

int main() {
    int n = 4;
    vector<vector<int>> adj(n);
    adj[0] = {1};
    adj[1] = {2};
    adj[2] = {0};
    adj[3] = {0};

    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) cout << "P" << u + 1 << " cites P" << v + 1 << "\n";
    }

    vector<int> color(n, 0);
    bool cycle = false;
    for (int u = 0; u < n && !cycle; u++) {
        if (color[u] == 0) cycle = hasCycle(u, adj, color);
    }

    cout << "Contains a cycle: " << (cycle ? "yes" : "no") << "\n";
    return 0;
}
