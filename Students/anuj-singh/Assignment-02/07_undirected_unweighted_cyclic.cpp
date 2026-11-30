#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool findCycle(int u, int parent, const vector<vector<int>> &adj, vector<bool> &seen) {
    seen[u] = true;
    for (int v : adj[u]) {
        if (!seen[v]) {
            if (findCycle(v, u, adj, seen)) return true;
        } else if (v != parent) {
            return true;
        }
    }
    return false;
}

int main() {
    vector<string> person = {"Asha", "Ravi", "Meena", "John"};
    int n = person.size();
    vector<vector<int>> adj(n);

    auto befriend = [&](int a, int b) {
        adj[a].push_back(b);
        adj[b].push_back(a);
        cout << person[a] << " -- " << person[b] << "\n";
    };

    befriend(0, 1);
    befriend(1, 2);
    befriend(2, 0);
    befriend(2, 3);

    vector<bool> seen(n, false);
    bool cycle = false;
    for (int u = 0; u < n && !cycle; u++) {
        if (!seen[u]) cycle = findCycle(u, -1, adj, seen);
    }

    cout << "Contains a cycle: " << (cycle ? "yes" : "no") << "\n";
    return 0;
}
