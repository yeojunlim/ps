#include <bits/stdc++.h>
using namespace std;
using pos_t = pair<double, double>; // x, y
using vtx_t = pair<double, int>; // weight, idx

int N;
vector<pos_t> stars;

inline double dist(pos_t v, pos_t u) {
    double x_dist = abs(v.first - u.first);
    double y_dist = abs(v.second - u.second);

    return sqrt(x_dist * x_dist + y_dist * y_dist);
}

double prim() {
    double total = 0;
    vector<bool> inTree(N, false);
    priority_queue<vtx_t, vector<vtx_t>, greater<vtx_t>> pq;

    pq.push({0, 0});
    while (!pq.empty()) {
        auto [w, v] = pq.top(); pq.pop();
        if (inTree[v]) continue;

        inTree[v] = true;
        total += w;

        for (int u = 0; u < stars.size(); u++) {
            if (!inTree[u]) pq.push({
                dist(stars[v], stars[u]),
                u
            });
        }
    }

    return total;
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    cin >> N; stars.resize(N);
    for (auto& [x, y] : stars) {
        cin >> x >> y;
    }

    cout << prim();

    return 0;
}