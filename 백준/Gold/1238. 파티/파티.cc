#include <bits/stdc++.h>
using namespace std;
using vtx_t = pair<int, int>; // {dist, vertex}

constexpr int MAX = 1002;

vector<vtx_t> adj[MAX], radj[MAX];
int dist[MAX], rdist[MAX];

void dijkstra(const int s, const vector<vtx_t>* adj_, int* dist_) {
    fill(dist_, dist_ + MAX, INT_MAX);
    priority_queue<vtx_t, vector<vtx_t>, greater<vtx_t>> pq;

    dist_[s] = 0;
    pq.push({0, s});
    while (!pq.empty()) {
        auto [d, v] = pq.top(); pq.pop();
        if (d > dist_[v]) continue;

        for (auto [w, nv] : adj_[v]) {
            if (d + w < dist_[nv]) {
                dist_[nv] = d + w;
                pq.push({dist_[nv], nv});
            }
        }
    }
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int N, M, X, s, e, T;

    cin >> N >> M >> X;
    for (int i = 0; i < M; i++) {
        cin >> s >> e >> T;
        adj[s].push_back({T, e});
        radj[e].push_back({T, s});
    }
    
    dijkstra(X, adj, dist); dijkstra(X, radj, rdist);
    
    int max_dist = INT_MIN;
    for (int i = 1; i <= N; i++) {
        max_dist = max(max_dist, dist[i] + rdist[i]);
    }

    cout << max_dist;

    return 0;
}