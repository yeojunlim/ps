#include <bits/stdc++.h>
using namespace std;
using pair_t = pair<int, int>;

constexpr int MAX = 201;

int ds[MAX], da[MAX], db[MAX];
vector<vector<pair_t>> adj;

void dijkstra(int s, int* dist) {
    priority_queue<pair_t, vector<pair_t>, greater<pair_t>> pq;
    fill(dist, dist + MAX, INT_MAX);
    
    dist[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > dist[v]) continue;

        for (auto [w, nv] : adj[v]) {
            if (dist[v] + w < dist[nv]) {
                dist[nv] = dist[v] + w;
                pq.push({dist[nv], nv});
            }
        }
    }
}

int solution(int n, int s, int a, int b, vector<vector<int>> fares) {
    adj.resize(n + 1);
    for (const auto& fare : fares) {
        adj[fare[0]].push_back({fare[2], fare[1]});
        adj[fare[1]].push_back({fare[2], fare[0]});
    }

    dijkstra(s, ds);
    dijkstra(a, da);
    dijkstra(b, db);

    int min_cost = INT_MAX;
    for (int k = 1; k <= n; k++) {
        min_cost = min(min_cost, ds[k] + da[k] + db[k]);
    }

    return min_cost;
}

int main() {
    cout << solution(6, 4, 6, 2, {{4, 1, 10}, {3, 5, 24}, {5, 6, 2}, {3, 1, 41}, {5, 1, 24}, {4, 6, 50}, {2, 4, 66}, {2, 3, 22}, {1, 6, 25}});

    return 0;
}