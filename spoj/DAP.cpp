#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
typedef long long ll;

static const int MAXN = 105;
static const ll INF = (ll)4e18;

int N;
ll W[MAXN][MAXN];
ll b[MAXN][MAXN];
ll u[MAXN], v[MAXN], p[MAXN], way[MAXN], minv[MAXN];
bool used[MAXN];

ll hungarianMin() {
    for (int i = 0; i <= N; ++i) { u[i] = 0; v[i] = 0; p[i] = 0; way[i] = 0; }
    for (int i = 1; i <= N; ++i) {
        p[0] = i;
        int j0 = 0;
        for (int j = 0; j <= N; ++j) { minv[j] = INF; used[j] = false; }
        do {
            used[j0] = true;
            int i0 = p[j0];
            ll delta = INF;
            int j1 = 0;
            for (int j = 1; j <= N; ++j) {
                if (!used[j]) {
                    ll cur = b[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
            }
            for (int j = 0; j <= N; ++j) {
                if (used[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0);
    }
    return -v[0];
}

ll maxWeightMatching() {
    if (N == 0) return 0;
    for (int i = 1; i <= N; ++i)
        for (int j = 1; j <= N; ++j)
            b[i][j] = -W[i - 1][j - 1];
    return -hungarianMin();
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            scanf("%lld", &W[i][j]);
    int M;
    scanf("%d", &M);
    char cmd[4];
    while (M--) {
        scanf("%s", cmd);
        if (cmd[0] == 'C') {
            int i, j; ll w;
            scanf("%d%d%lld", &i, &j, &w);
            W[i][j] = w;
        } else if (cmd[0] == 'X') {
            int i;
            scanf("%d", &i);
            for (int j = 0; j < N; ++j) scanf("%lld", &W[i][j]);
        } else if (cmd[0] == 'Y') {
            int i;
            scanf("%d", &i);
            for (int j = 0; j < N; ++j) scanf("%lld", &W[j][i]);
        } else if (cmd[0] == 'A') {
            ++N;
            for (int i = 0; i < N - 1; ++i) W[i][N - 1] = 0;
            for (int j = 0; j < N; ++j) W[N - 1][j] = 0;
        } else if (cmd[0] == 'Q') {
            printf("%lld\n", maxWeightMatching());
        }
    }
    return 0;
}
