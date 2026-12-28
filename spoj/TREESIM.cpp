#include <bits/stdc++.h>
using namespace std;
struct TInfo {
    int n = 0;
    vector<long long> lab;
    vector<int> l;
    vector<int> keyroots;
};
static TInfo buildInfo(int n, const vector<long long>& label, const vector<vector<int>>& child, int root) {
    TInfo T;
    T.n = n;
    T.lab.assign(n + 1, 0);
    T.l.assign(n + 1, 0);
    vector<int> parentOrig(n, -1);
    for (int u = 0; u < n; u++) for (int v : child[u]) parentOrig[v] = u;
    vector<int> idxOrig(n, -1);
    int timer = 0;
    function<int(int)> dfs = [&](int u) -> int {
        int firstIdx = -1;
        for (int v : child[u]) {
            int r = dfs(v);
            if (firstIdx == -1) firstIdx = r;
        }
        int my = ++timer;
        idxOrig[u] = my;
        T.lab[my] = label[u];
        if (child[u].empty()) T.l[my] = my;
        else T.l[my] = T.l[firstIdx];
        return my;
    };
    dfs(root);
    for (int u = 0; u < n; u++) {
        int p = parentOrig[u];
        int my = idxOrig[u];
        if (p == -1 || T.l[my] != T.l[idxOrig[p]]) T.keyroots.push_back(my);
    }
    sort(T.keyroots.begin(), T.keyroots.end());
    return T;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<long long> lab1(n), lab2(m);
    vector<vector<int>> ch1(n), ch2(m);
    vector<int> isChild1(n, 0), isChild2(m, 0);
    for (int i = 0; i < n; i++) {
        int c;
        cin >> lab1[i] >> c;
        ch1[i].resize(c);
        for (int j = 0; j < c; j++) { cin >> ch1[i][j]; isChild1[ch1[i][j]] = 1; }
    }
    for (int i = 0; i < m; i++) {
        int c;
        cin >> lab2[i] >> c;
        ch2[i].resize(c);
        for (int j = 0; j < c; j++) { cin >> ch2[i][j]; isChild2[ch2[i][j]] = 1; }
    }
    int root1 = 0, root2 = 0;
    for (int i = 0; i < n; i++) if (!isChild1[i]) root1 = i;
    for (int i = 0; i < m; i++) if (!isChild2[i]) root2 = i;
    TInfo A = buildInfo(n, lab1, ch1, root1);
    TInfo B = buildInfo(m, lab2, ch2, root2);
    int N = A.n, M = B.n;
    vector<vector<int>> td(N + 1, vector<int>(M + 1, 0));
    vector<vector<int>> fd(N + 1, vector<int>(M + 1, 0));
    int rootForestDist = 0;
    for (int ii : A.keyroots) {
        for (int jj : B.keyroots) {
            int li = A.l[ii], lj = B.l[jj];
            int ni = ii - li + 1, nj = jj - lj + 1;
            fd[0][0] = 0;
            for (int di = 1; di <= ni; di++) fd[di][0] = fd[di-1][0] + 1;
            for (int dj = 1; dj <= nj; dj++) fd[0][dj] = fd[0][dj-1] + 1;
            for (int di = 1; di <= ni; di++) {
                int i1 = li + di - 1;
                for (int dj = 1; dj <= nj; dj++) {
                    int j1 = lj + dj - 1;
                    if (A.l[i1] == li && B.l[j1] == lj) {
                        int rel = (A.lab[i1] != B.lab[j1]) ? 1 : 0;
                        int v = min(fd[di-1][dj] + 1, fd[di][dj-1] + 1);
                        v = min(v, fd[di-1][dj-1] + rel);
                        fd[di][dj] = v;
                        td[i1][j1] = v;
                    } else {
                        int v = min(fd[di-1][dj] + 1, fd[di][dj-1] + 1);
                        int di2 = A.l[i1] - li;
                        int dj2 = B.l[j1] - lj;
                        v = min(v, fd[di2][dj2] + td[i1][j1]);
                        fd[di][dj] = v;
                    }
                }
            }
            if (ii == N && jj == M) {
                rootForestDist = fd[ni - 1][nj - 1];
            }
        }
    }
    cout << (rootForestDist + (A.lab[N] != B.lab[M] ? 1 : 0)) << '\n';
    return 0;
}
