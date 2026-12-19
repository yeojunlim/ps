#include <bits/stdc++.h>
using namespace std;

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

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int n, m, cmd, a, b;

    cin >> n >> m;
    DisjointSet ds(n + 1);

    while (m--) {
        cin >> cmd >> a >> b;
        if (cmd == 0) ds.unite(a, b);
        else if (ds(a, b)) cout << "YES\n";
        else cout << "NO\n";
    }

    return 0;
}