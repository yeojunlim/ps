#include <bits/stdc++.h>
using namespace std;
using edges_t = vector<tuple<int, int, int>>;

class DisjointSet {
public:
    DisjointSet(int n): parents(n), rank(n, 1) {
        iota(parents.begin(), parents.end(), 0);
    }

    int find(int v) {
        if (parents[v] == v) return v;
        return parents[v] = find(parents[v]);
    }

    bool unite(int v, int u) {
        v = find(v); u = find(u);
        if (v == u) return false;

        if (rank[v] < rank[u]) swap(v, u);
        else if (rank[v] == rank[u]) rank[v]++;
        parents[u] = v;
        return true;
    }

    bool operator()(int v, int u) {
        return find(v) == find(u);
    }

private:
    vector<int> parents, rank;
};

int kruskal(int N, edges_t& edges) {
    int total = 0;
    DisjointSet ds(N + 1);
    sort(edges.begin(), edges.end());

    for (auto [c, a, b] : edges) {
        if (ds(a, b)) continue;
        total += c;
        ds.unite(a, b);
    }

    return total;
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int N, M, a, b, c;
    edges_t edges;

    cin >> N >> M;
    edges.resize(N + 1);
    while (M--) {
        cin >> a >> b >> c;
        edges.push_back({c, a, b});
    }

    cout << kruskal(N, edges);

    return 0;
}