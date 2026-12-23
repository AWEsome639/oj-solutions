#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> to(N + 1), vis(N + 1, 0);
    for (int i = 1; i <= N; ++i) scanf("%d", &to[i]);
    string res(N, 'A');
    long long extra[3] = {0, 0, 0};
    for (int s = 1; s <= N; ++s) {
        if (vis[s]) continue;
        vector<int> cyc;
        int x = s;
        while (!vis[x]) { vis[x] = 1; cyc.push_back(x); x = to[x]; }
        int L = (int)cyc.size();
        int r = L % 3, q = L / 3;
        int ord[3] = {0, 1, 2};
        sort(ord, ord + 3, [&](int a, int b) { return extra[a] < extra[b]; });
        int chosen[2] = {-1, -1};
        for (int k = 0; k < r; ++k) { chosen[k] = ord[k]; extra[ord[k]]++; }
        int mapcol[3]; // canonical A,B,C -> actual color
        auto canonical = [&](int pos) -> int {
            if (r == 0) return pos % 3;
            if (r == 1) {
                if (pos == 0) return 0;
                if (pos == 1) return 1;
                if (pos == 2) return 0;
                if (pos == 3) return 2;
                return (pos - 4) % 3;
            } else {
                if (L == 2) return pos;
                if (pos == 0) return 0;
                if (pos == 1) return 1;
                if (pos == 2) return 0;
                if (pos == 3) return 2;
                if (pos == 4) return 1;
                return (pos - 5) % 3;
            }
        };
        if (r == 0) {
            mapcol[0] = 0; mapcol[1] = 1; mapcol[2] = 2;
        } else if (r == 1) {
            int X = chosen[0];
            int others[2], k = 0;
            for (int c = 0; c < 3; ++c) if (c != X) others[k++] = c;
            mapcol[0] = X; mapcol[1] = others[0]; mapcol[2] = others[1];
        } else {
            int X = chosen[0], Y = chosen[1], Z = 3 - X - Y;
            mapcol[0] = X; mapcol[1] = Y; mapcol[2] = Z;
        }
        for (int pos = 0; pos < L; ++pos) {
            int actual = mapcol[canonical(pos)];
            res[cyc[pos] - 1] = char('A' + actual);
        }
    }
    printf("%s\n", res.c_str());
    return 0;
}
