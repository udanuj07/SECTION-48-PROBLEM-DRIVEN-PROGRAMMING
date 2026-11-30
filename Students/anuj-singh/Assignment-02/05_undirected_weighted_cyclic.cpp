#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

int main() {
    vector<string> city = {"Delhi", "Agra", "Jaipur", "Gwalior"};
    int n = city.size();
    vector<vector<pair<int, int>>> adj(n);

    auto addRoad = [&](int a, int b, int km) {
        adj[a].push_back({b, km});
        adj[b].push_back({a, km});
        cout << city[a] << " -- " << city[b] << " (" << km << " km)\n";
    };

    addRoad(0, 1, 230);
    addRoad(0, 2, 280);
    addRoad(2, 1, 240);
    addRoad(1, 3, 120);
    addRoad(2, 3, 350);

    vector<int> dist(n, 1000000000);
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
    dist[0] = 0;
    pq.push({0, 0});
    while (!pq.empty()) {
        auto [d, u] = pq.top();
        pq.pop();
        if (d > dist[u]) continue;
        for (auto [v, km] : adj[u]) {
            if (d + km < dist[v]) {
                dist[v] = d + km;
                pq.push({dist[v], v});
            }
        }
    }

    for (int i = 1; i < n; i++) {
        cout << "Shortest Delhi to " << city[i] << ": " << dist[i] << " km\n";
    }
    return 0;
}
