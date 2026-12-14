#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<int> C;
vector<int> Lk, Rk;           // nearest key room on each side for each door
vector<vector<int>> keys;     // keys[type] = rooms holding that key
vector<int> L, R, state;      // 0 unseen, 1 on stack, 2 solved

bool openDoor(int d, int l, int r) {
    return Lk[d] >= l || Rk[d] <= r;
}

void solve(int x) {
    vector<int> st;
    st.push_back(x);
    state[x] = 1;
    L[x] = R[x] = x;
    while (!st.empty()) {
        int u = st.back();
        bool moved = false;
        if (L[u] > 1) {
            int d = L[u] - 1;
            if (openDoor(d, L[u], R[u])) {
                L[u]--;
                moved = true;
                int v = L[u];
                if (state[v] == 0) {
                    state[v] = 1;
                    L[v] = R[v] = v;
                    st.push_back(v);
                } else {
                    L[u] = min(L[u], L[v]);
                    R[u] = max(R[u], R[v]);
                }
            }
        }
        if (!moved && R[u] < n) {
            int d = R[u];
            if (openDoor(d, L[u], R[u])) {
                R[u]++;
                moved = true;
                int v = R[u];
                if (state[v] == 0) {
                    state[v] = 1;
                    L[v] = R[v] = v;
                    st.push_back(v);
                } else {
                    L[u] = min(L[u], L[v]);
                    R[u] = max(R[u], R[v]);
                }
            }
        }
        if (!moved) {
            state[u] = 2;
            st.pop_back();
            if (!st.empty()) {
                int p = st.back();
                L[p] = min(L[p], L[u]);
                R[p] = max(R[p], R[u]);
            }
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    C.assign(n + 1, 0);
    for (int i = 1; i < n; i++) scanf("%d", &C[i]);
    keys.assign(n + 1, {});
    for (int i = 1; i <= n; i++) {
        int b;
        scanf("%d", &b);
        while (b--) {
            int a;
            scanf("%d", &a);
            keys[a].push_back(i);
        }
    }
    Lk.assign(n + 1, 0);
    Rk.assign(n + 1, n + 1);
    for (int d = 1; d < n; d++) {
        auto &v = keys[C[d]];
        auto it = upper_bound(v.begin(), v.end(), d);
        Lk[d] = (it == v.begin()) ? 0 : *(it - 1);
        it = lower_bound(v.begin(), v.end(), d + 1);
        Rk[d] = (it == v.end()) ? n + 1 : *it;
    }
    L.assign(n + 1, 0);
    R.assign(n + 1, 0);
    state.assign(n + 1, 0);
    for (int i = 1; i <= n; i++)
        if (state[i] == 0) solve(i);

    scanf("%d", &q);
    while (q--) {
        int x, y;
        scanf("%d%d", &x, &y);
        if (L[x] <= y && y <= R[x]) printf("YES\n");
        else printf("NO\n");
    }
    return 0;
}
