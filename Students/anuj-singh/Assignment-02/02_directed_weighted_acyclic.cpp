#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> task = {"Plan", "Design", "Database", "Code", "Release"};
    vector<vector<pair<int, int>>> adj(task.size());
    adj[0] = {{1, 2}, {2, 2}};
    adj[1] = {{3, 4}};
    adj[2] = {{3, 6}};
    adj[3] = {{4, 5}};

    vector<int> start(task.size(), 0);
    for (size_t u = 0; u < adj.size(); u++) {
        for (auto [v, days] : adj[u]) {
            cout << task[u] << " -> " << task[v] << " (" << days << " days)\n";
            start[v] = max(start[v], start[u] + days);
        }
    }

    cout << "Earliest start of " << task.back() << ": day " << start.back() << "\n";
    return 0;
}
