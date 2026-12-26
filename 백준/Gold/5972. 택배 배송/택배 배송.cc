#include <bits/stdc++.h>
using namespace std;
using pii = pair<int, int>;
using adj_t = vector<vector<pii>>;

constexpr int MAX = 50'001;

int dist[MAX];

void dijkstra(const adj_t& adj, int s) {
    fill(dist, dist + MAX, INT_MAX);
    priority_queue<pii, vector<pii>, greater<pii>> pq;

    dist[s] = 0;
    pq.push({0, s});

    while (!pq.empty()) {
        auto [vw, v] = pq.top(); pq.pop();
        if (vw > dist[v]) continue;

        for (auto [uw, u] : adj[v]) {
            if (dist[v] + uw < dist[u]) {
                dist[u] = dist[v] + uw;
                pq.push({dist[u], u});
            }
        }
    }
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

    dijkstra(adj, 1);
    cout << dist[N];

    return 0;
}
