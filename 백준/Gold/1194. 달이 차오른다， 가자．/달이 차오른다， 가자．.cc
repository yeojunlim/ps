#include <bits/stdc++.h>
using namespace std;

constexpr int MAX = 51;
constexpr int dr[] = {0, 1, 0, -1};
constexpr int dc[] = {1, 0, -1, 0};

inline bool isKey(char c) {
    return
        c == 'a' ||
        c == 'b' ||
        c == 'c' ||
        c == 'd' ||
        c == 'e' ||
        c == 'f';
}

inline bool isDoor(char c) {
    return
        c == 'A' ||
        c == 'B' ||
        c == 'C' ||
        c == 'D' ||
        c == 'E' ||
        c == 'F';
}

int N, M;
char maze[MAX][MAX];
int init_r, init_c;

queue<tuple<int, int, int>> q;
int dist[MAX][MAX][(1 << 6) + 1];
int bfs() {
    q.push({init_r, init_c, 0});
    dist[init_r][init_c][0] = 0;

    while (!q.empty()) {
        auto [r, c, k] = q.front(); q.pop();
        if (maze[r][c] == '1') return dist[r][c][k];

        for (int d = 0; d < 4; d++) {
            int nr = r + dr[d], nc = c + dc[d], nk = k;
            if (nr < 0 || N <= nr || nc < 0 || M <= nc) continue;

            if (isKey(maze[nr][nc])) nk |= (1 << (maze[nr][nc] - 'a'));
            if (dist[nr][nc][nk] || maze[nr][nc] == '#' || (isDoor(maze[nr][nc]) && !(nk & (1 << (maze[nr][nc] - 'A'))))) continue;

            dist[nr][nc][nk] = dist[r][c][k] + 1;
            q.push({nr, nc, nk});
        }
    }

    return -1;
}

int main() {
    cin.tie(nullptr)->sync_with_stdio(false);

    cin >> N >> M;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            cin >> maze[i][j];
            if (maze[i][j] == '0') {
                init_r = i;
                init_c = j;
            }
        }
    }

    cout << bfs();

    return 0;
}