#include <bits/stdc++.h>
using namespace std;
static const int A = 11;
static const int INF = 0x3f3f3f3f;
int f[2][A], g[2][A][A];
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    static char s[70005];
    scanf("%s", s);
    vector<int> ch(1, 0);
    vector<char> must(1, 0);
    int cnt = 0;
    bool ife = true;
    for (int i = 0; i < N; i++) {
        if (s[i] == 'e') { cnt++; ife = true; }
        else {
            ch.push_back(s[i] - 'a');
            must.push_back(ife ? 1 : 0);
            ife = false;
        }
    }
    int M = (int)ch.size() - 1;
    for (int j = 0; j < A; j++) { f[0][j] = INF; for (int k = 0; k < A; k++) g[0][j][k] = INF; }
    f[0][ch[1]] = 0;
    int cur = 0, nxt = 1;
    for (int i = 1; i <= M; i++) {
        int si = ch[i];
        for (int j = 0; j < A; j++) {
            int t = INF;
            if (j != si && !must[i]) t = min(t, f[cur][j]);
            t = min(t, f[cur][si] + 2);
            if (j != si) t = min(t, g[cur][si][j]);
            t = min(t, g[cur][si][si] + 2);
            f[nxt][j] = t;
            for (int k = 0; k < A; k++) {
                t = INF;
                if (j != si) t = min(t, f[cur][j] + 3);
                t = min(t, f[cur][si] + 5);
                if (j != si && k != si) t = min(t, g[cur][j][k] + 1);
                if (j != si) t = min(t, g[cur][j][si] + 3);
                if (k != si) t = min(t, g[cur][si][k] + 3);
                t = min(t, g[cur][si][si] + 5);
                g[nxt][j][k] = t;
            }
        }
        swap(cur, nxt);
    }
    printf("%d\n", f[cur][10] + 2 * cnt - 2);
    return 0;
}
