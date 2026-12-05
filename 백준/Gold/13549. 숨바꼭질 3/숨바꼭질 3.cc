#include <bits/stdc++.h>
using namespace std;

constexpr int MAX = 200'001;

struct Vertex {
    int v, d;

    bool operator()(Vertex x, Vertex y) {
        return x.d > y.d;
    }
};

int dijkstra(int s, int e) {
    int dist[MAX]; fill(dist, dist + MAX, INT_MAX);
    priority_queue<Vertex, vector<Vertex>, Vertex> pq;

    pq.push(Vertex{s, 0});
    while (!pq.empty()) {
        auto [v, d] = pq.top(); pq.pop();
        if (d > dist[v]) continue;

        Vertex nvs[] = {{v - 1, d + 1}, {v + 1, d + 1}, {v * 2, d}};
        for (auto [nv, nd] : nvs) {
            if (0 <= nv && nv < MAX && nd < dist[nv]) {
                dist[nv] = nd;
                pq.push(Vertex{nv, nd});
            }
        }
    }

    return dist[e];
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int N, K;

    cin >> N >> K;

    if (N >= K) {
        cout << N - K;
        return 0;
    }

    cout << dijkstra(N, K);

    return 0;
}