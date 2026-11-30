#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

struct Cable {
    int cost, a, b;
};

int findRoot(vector<int> &parent, int x) {
    while (parent[x] != x) {
        parent[x] = parent[parent[x]];
        x = parent[x];
    }
    return x;
}

int main() {
    int offices = 5;
    vector<Cable> cables = {{7, 0, 1}, {3, 0, 2}, {4, 1, 2},
                            {6, 1, 3}, {8, 2, 3}, {5, 3, 4}};

    sort(cables.begin(), cables.end(),
         [](const Cable &x, const Cable &y) { return x.cost < y.cost; });

    vector<int> parent(offices);
    iota(parent.begin(), parent.end(), 0);

    int total = 0, used = 0;
    for (const Cable &c : cables) {
        int ra = findRoot(parent, c.a);
        int rb = findRoot(parent, c.b);
        if (ra == rb) continue;
        parent[ra] = rb;
        total += c.cost;
        used++;
        cout << "Office " << c.a << " -- Office " << c.b << " (cost " << c.cost << ")\n";
    }

    cout << "Edges: " << used << ", total cost: " << total << "\n";
    return 0;
}
