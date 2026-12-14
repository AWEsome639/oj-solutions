#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef pair<int, int> pii;

const int MAXN = 200000;

int N, M, A[MAXN + 10];
vector<int> adj[MAXN + 10];

int P, Q;
int DP[MAXN + 10], DQ[MAXN + 10];

void dfs(int now, int bef, int *D, int dep) {
    D[now] = dep;
    for (int nxt : adj[now]) {
        if (nxt == bef) continue;
        dfs(nxt, now, D, dep + 1);
    }
}

int H[MAXN + 10];
vector<int> chd[MAXN + 10];

void dfs2(int now, int bef) {
    H[now] = 0;
    chd[now].clear();
    for (int nxt : adj[now]) {
        if (nxt == bef) continue;
        chd[now].push_back(nxt);
        dfs2(nxt, now);
        H[now] = max(H[now], H[nxt] + 1);
    }
    sort(chd[now].begin(), chd[now].end(),
         [](const int &p, const int &q) { return H[p] > H[q]; });
}

int cnt[MAXN + 10], chk[MAXN + 10], ans[MAXN + 10];
vector<pii> V;

void dfs3(int now, int bef, int dep) {
    if (chd[now].size() == 0) {
        if (chk[now]) ans[now] = (int)V.size();
    } else if (chd[now].size() == 1) {
        if ((V.empty() || V.back().first != dep) && !cnt[A[now]]) {
            V.push_back({dep, A[now]});
            cnt[A[now]]++;
        }
        dfs3(chd[now][0], now, dep + 1);
        while (!V.empty() && V.back().first >= dep - H[now]) {
            cnt[V.back().second]--;
            V.pop_back();
        }
        if (chk[now]) ans[now] = (int)V.size();
    } else {
        while (!V.empty() && V.back().first >= dep - H[chd[now][1]] - 1) {
            cnt[V.back().second]--;
            V.pop_back();
        }
        if ((V.empty() || V.back().first != dep) && !cnt[A[now]]) {
            V.push_back({dep, A[now]});
            cnt[A[now]]++;
        }
        dfs3(chd[now][0], now, dep + 1);
        while (!V.empty() && V.back().first >= dep - H[chd[now][0]] - 1) {
            cnt[V.back().second]--;
            V.pop_back();
        }
        for (size_t i = 1; i < chd[now].size(); i++) {
            int nxt = chd[now][i];
            if ((V.empty() || V.back().first != dep) && !cnt[A[now]]) {
                V.push_back({dep, A[now]});
                cnt[A[now]]++;
            }
            dfs3(nxt, now, dep + 1);
        }
        while (!V.empty() && V.back().first >= dep - H[now]) {
            cnt[V.back().second]--;
            V.pop_back();
        }
        if (chk[now]) ans[now] = (int)V.size();
    }
}

int main() {
    scanf("%d%d", &N, &M);
    for (int i = 1; i < N; i++) {
        int u, v;
        scanf("%d%d", &u, &v);
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    for (int i = 1; i <= N; i++) scanf("%d", &A[i]);

    dfs(1, 1, DP, 0); P = 1;
    for (int i = 1; i <= N; i++) if (DP[P] < DP[i]) P = i;
    dfs(P, P, DP, 0); Q = 1;
    for (int i = 1; i <= N; i++) if (DP[Q] < DP[i]) Q = i;
    dfs(Q, Q, DQ, 0);

    memset(chk, 0, sizeof(chk));
    memset(cnt, 0, sizeof(cnt));
    V.clear();
    for (int i = 1; i <= N; i++) if (DP[i] > DQ[i]) chk[i] = 1;
    dfs2(P, P);
    dfs3(P, P, 0);

    memset(chk, 0, sizeof(chk));
    memset(cnt, 0, sizeof(cnt));
    V.clear();
    for (int i = 1; i <= N; i++) if (DP[i] <= DQ[i]) chk[i] = 1;
    dfs2(Q, Q);
    dfs3(Q, Q, 0);

    for (int i = 1; i <= N; i++) printf("%d\n", ans[i]);
    return 0;
}
// Time: O(N log N), Memory: O(N)
