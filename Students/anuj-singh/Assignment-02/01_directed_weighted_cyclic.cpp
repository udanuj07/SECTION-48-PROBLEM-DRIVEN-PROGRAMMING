// Graph type: Directed, Weighted, Cyclic
// Example: weighted state machine of a traffic signal.
// Properties:
//  - Directed: a transition goes only from one state to the next.
//  - Weighted: each edge stores the seconds spent before the transition.
//  - Cyclic: RED -> GREEN -> YELLOW -> RED repeats.

#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Edge {
    int to;
    int seconds;
};

int main() {
    vector<string> state = {"RED", "GREEN", "YELLOW"};
    vector<vector<Edge>> adj(state.size());
    adj[0].push_back({1, 60});
    adj[1].push_back({2, 45});
    adj[2].push_back({0, 5});

    for (size_t u = 0; u < adj.size(); u++) {
        for (const Edge &e : adj[u]) {
            cout << state[u] << " -> " << state[e.to] << " (" << e.seconds << " s)\n";
        }
    }

    // Follow the transitions until we return to the starting state.
    int current = 0, total = 0;
    do {
        total += adj[current][0].seconds;
        current = adj[current][0].to;
    } while (current != 0);

    cout << "One full cycle takes " << total << " s\n";
    return 0;
}
