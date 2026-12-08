// LOJ 10028 「一本通 1.4 例 3」Knight Moves
// BFS 求棋盘上骑士最少步数
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <set>
#include <queue>
#include <iostream>
using namespace std;

static int dist_[90100];
static int q_[90100];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    static const int dx[8] = { 1, 1, 2, 2, -1, -1, -2, -2 };
    static const int dy[8] = { 2, -2, 1, -1, 2, -2, 1, -1 };
    while (T--) {
        int L, sx, sy, tx, ty;
        if (scanf("%d %d %d %d %d", &L, &sx, &sy, &tx, &ty) != 5) return 0;
        int N = L * L;
        for (int i = 0; i < N; ++i) dist_[i] = -1;
        int s = sx * L + sy, t = tx * L + ty;
        int head = 0, tail = 0;
        q_[tail++] = s;
        dist_[s] = 0;
        while (head < tail) {
            int u = q_[head++];
            if (u == t) break;
            int ux = u / L, uy = u - ux * L;
            int du = dist_[u] + 1;
            for (int k = 0; k < 8; ++k) {
                int nx = ux + dx[k], ny = uy + dy[k];
                if (nx < 0 || nx >= L || ny < 0 || ny >= L) continue;
                int v = nx * L + ny;
                if (dist_[v] == -1) {
                    dist_[v] = du;
                    q_[tail++] = v;
                }
            }
        }
        printf("%d\n", dist_[t]);
    }
    return 0;
}
