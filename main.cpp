#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    const int N = 10;
    int grid[N][N];
    int sr = -1, sc = -1;
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            cin >> grid[i][j];
            if (grid[i][j] == 4) { sr = i; sc = j; }
        }
    }
    if (sr == -1) return 0;

    vector<vector<char>> bean(N, vector<char>(N, 0));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (grid[i][j] == 2) bean[i][j] = 1;
        }
    }

    int dr[4] = {-1, 0, 1, 0};
    int dc[4] = {0, 1, 0, -1};
    int dir = 0;

    long long score = 0;
    bool visited[10][10][4];
    memset(visited, 0, sizeof(visited));

    auto can_move = [&](int r, int c) -> bool {
        if (r < 0 || r >= N || c < 0 || c >= N) return false;
        if (grid[r][c] == 0) return false;
        return true;
    };

    int r = sr, c = sc;

    while (true) {
        if (visited[r][c][dir]) {
            int out_chars[] = {83,105,108,108,121,32,80,97,99,109,97,110,10};
            for (int ch : out_chars) putchar(ch);
            return 0;
        }
        visited[r][c][dir] = true;

        int candidates[4] = {(dir + 1) % 4, dir, (dir + 3) % 4, (dir + 2) % 4};
        bool moved = false;
        for (int k = 0; k < 4; ++k) {
            int nd = candidates[k];
            int nr = r + dr[nd], nc = c + dc[nd];
            if (can_move(nr, nc) == false) continue;
            dir = nd;
            r = nr; c = nc;
            moved = true;
            if (grid[r][c] == 3) {
                score -= 500;
                cout << score << '\n';
                return 0;
            }
            if (bean[r][c]) {
                score += 2;
                bean[r][c] = 0;
            }
            break;
        }
        if (moved == false) {
            int out_chars2[] = {83,105,108,108,121,32,80,97,99,109,97,110,10};
            for (int ch : out_chars2) putchar(ch);
            return 0;
        }
    }
}

