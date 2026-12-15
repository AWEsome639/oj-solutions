#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<string> g(N);
    for (int i = 0; i < N; i++) {
        g[i].resize(M);
        scanf("%s", &g[i][0]);
    }

    vector<int> left_, right_, up_, down_, rr, cc;
    vector<char> dir;
    long long maxC = (long long)N * M;
    if (maxC > 0) {
        left_.reserve(maxC); right_.reserve(maxC);
        up_.reserve(maxC); down_.reserve(maxC);
        rr.reserve(maxC); cc.reserve(maxC); dir.reserve(maxC);
    }
    vector<int> lastCol(M, -1);

    for (int i = 0; i < N; i++) {
        int lastRow = -1;
        for (int j = 0; j < M; j++) {
            char ch = g[i][j];
            if (ch == '.') continue;
            int id = (int)rr.size();
            rr.push_back(i); cc.push_back(j); dir.push_back(ch);
            left_.push_back(lastRow);
            right_.push_back(-1);
            if (lastRow != -1) right_[lastRow] = id;
            lastRow = id;
            up_.push_back(lastCol[j]);
            down_.push_back(-1);
            if (lastCol[j] != -1) down_[lastCol[j]] = id;
            lastCol[j] = id;
        }
    }
    int C = (int)rr.size();
    vector<unsigned char> state(C, 0); // 0 waiting, 1 queued, 2 removed
    vector<int> q;
    q.reserve(C);

    // inline lambda not generic; C++11 supports lambda with captures
    auto isFree = [&](int v) -> bool {
        char ch = dir[v];
        if (ch == 'E') return right_[v] == -1;
        if (ch == 'W') return left_[v] == -1;
        if (ch == 'S') return down_[v] == -1;
        return up_[v] == -1; // 'N'
    };
    auto tryPush = [&](int v) {
        if (v == -1) return;
        if (state[v] == 0 && isFree(v)) {
            state[v] = 1;
            q.push_back(v);
        }
    };
    for (int v = 0; v < C; v++) tryPush(v);

    string out;
    out.reserve((size_t)C * 9);
    size_t head = 0;
    char buf[32];
    while (head < q.size()) {
        int v = q[head++];
        state[v] = 2;
        int len = snprintf(buf, sizeof(buf), "(%d,%d)\n", rr[v], cc[v]);
        out.append(buf, len);
        int l = left_[v], r = right_[v];
        int u = up_[v], d = down_[v];
        if (l != -1) right_[l] = r;
        if (r != -1) left_[r] = l;
        if (u != -1) down_[u] = d;
        if (d != -1) up_[d] = u;
        tryPush(l); tryPush(r); tryPush(u); tryPush(d);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
