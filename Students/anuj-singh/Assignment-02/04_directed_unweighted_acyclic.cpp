#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> module = {"utils", "network", "storage", "app", "tests"};
    int n = module.size();
    vector<vector<int>> adj(n);
    adj[0] = {1, 2};
    adj[1] = {3};
    adj[2] = {3};
    adj[3] = {4};

    vector<int> indegree(n, 0);
    for (int u = 0; u < n; u++) {
        for (int v : adj[u]) indegree[v]++;
    }

    queue<int> ready;
    for (int u = 0; u < n; u++) {
        if (indegree[u] == 0) ready.push(u);
    }

    int built = 0;
    cout << "Build order:";
    while (!ready.empty()) {
        int u = ready.front();
        ready.pop();
        cout << " " << module[u];
        built++;
        for (int v : adj[u]) {
            if (--indegree[v] == 0) ready.push(v);
        }
    }

    cout << "\nAcyclic: " << (built == n ? "yes" : "no") << "\n";
    return 0;
}
