#include <bits/stdc++.h>
using namespace std;
using pair_t = pair<int, int>;
using adj_t = vector<vector<pair_t>>;

int prim(int M, const adj_t& adj) {
    int total = 0;
    vector<bool> inTree(M + 1, false);
    priority_queue<pair_t, vector<pair_t>, greater<pair_t>> pq;

    pq.push({0, 1});
    while (!pq.empty()) {
        auto [vw, v] = pq.top(); pq.pop();
        if (inTree[v]) continue;

        inTree[v] = true;
        total += vw;

        for (auto [uw, u] : adj[v]) {
            if (!inTree[u]) pq.push({uw, u});
        }
    }

    return total;
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int M, N, x, y, z;
    int total_weight;
    adj_t adj;

    while (true) {
        total_weight = 0;
        adj.clear();

        cin >> M >> N;
        if (M == 0 && N == 0) break;

        adj.resize(M + 1);
        while (N--) {
            cin >> x >> y >> z;
            total_weight += z;
            adj[x].push_back({z, y});
            adj[y].push_back({z, x});
        }

        cout << total_weight - prim(M, adj) << '\n';
    }

    return 0;
}