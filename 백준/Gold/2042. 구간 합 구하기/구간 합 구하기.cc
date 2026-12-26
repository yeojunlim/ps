#include <bits/stdc++.h>
using namespace std;
using ll = long long;

class SegTree {
public:
    explicit SegTree(int n): tree(n * 4 + 1) {}
    explicit SegTree(int n, const vector<ll>& arr): tree(n * 4 + 1) {
        build(arr, 1, 1, n);
    }

    void build(const vector<ll>& arr, int node, int s, int e) {
        if (s == e) {
            tree[node] = arr[s];
            return;
        }

        int mid = (s + e) / 2;
        build(arr, node * 2, s, mid);
        build(arr, node * 2 + 1, mid + 1, e);
        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }

    ll query(int node, int s, int e, int l, int r) {
        if (e < l || r < s) return 0;
        if (l <= s && e <= r) return tree[node];
        
        int mid = (s + e) / 2;
        ll leftSum = query(node * 2, s, mid, l, r);
        ll rightSum = query(node * 2 + 1, mid + 1, e, l, r);
        return leftSum + rightSum;
    }

    void update(int node, int s, int e, int pos, ll val) {
        if (s >= e) {
            tree[node] = val;
            return;
        }

        int mid = (s + e) / 2;
        if (pos <= mid) update(node * 2, s, mid, pos, val);
        else update(node * 2 + 1, mid + 1, e, pos, val);

        tree[node] = tree[node * 2] + tree[node * 2 + 1];
    }
private:
    vector<ll> tree;
};

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    int N, M, K, a, b;
    ll c;
    vector<ll> arr;

    cin >> N >> M >> K;
    arr.resize(N + 1);
    for (int i = 1; i <= N; i++) cin >> arr[i];

    SegTree tree(N, arr);
    for (int i = M + K; i--; ) {
        cin >> a >> b >> c;
        if (a == 1) tree.update(1, 1, N, b, c);
        else cout << tree.query(1, 1, N, b, c) << '\n';
    }

    return 0;
}
