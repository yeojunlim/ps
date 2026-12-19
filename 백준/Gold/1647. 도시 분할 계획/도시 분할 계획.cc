#include <bits/stdc++.h>
using namespace std;
using pair_t = pair<int, int>;
using adj_t = vector<vector<pair_t>>;

int prim(int N, const adj_t& adj) {
    int total = 0, max_weight = 0;
    vector<bool> inTree(N + 1, false);
    priority_queue<pair_t, vector<pair_t>, greater<pair_t>> pq;

    pq.push({0, 1});
    while (!pq.empty()) {
        auto [vw, v] = pq.top(); pq.pop();
        if (inTree[v]) continue;

        inTree[v] = true;
        total += vw;
        max_weight = max(max_weight, vw);

        for (auto [uw, u] : adj[v]) {
            if (!inTree[u]) pq.push({uw, u});
        }
    }

    return total - max_weight;
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int N, M, A, B, C;
    adj_t adj;

    cin >> N >> M;
    adj.resize(N + 1);
    while (M--) {
        cin >> A >> B >> C;
        adj[A].push_back({C, B});
        adj[B].push_back({C, A});
    }

    cout << prim(N, adj);

    return 0;
}