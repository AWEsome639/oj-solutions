#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> a;
vector<array<int,2>> son;
vector<int> cnt;
vector<int> root;

int newNode() {
    son.push_back({0, 0});
    cnt.push_back(0);
    return (int)son.size() - 1;
}

int insert(int prev, int x) {
    int ret = newNode();
    int cur = ret;
    for (int bit = 29; bit >= 0; bit--) {
        int b = (x >> bit) & 1;
        son[cur][b ^ 1] = son[prev][b ^ 1];
        int nxt = newNode();
        son[cur][b] = nxt;
        cnt[cur] = cnt[prev] + 1;
        prev = son[prev][b];
        cur = nxt;
    }
    cnt[cur] = cnt[prev];
    return ret;
}

int query(int r1, int r2, int x) {
    int ans = 0;
    for (int bit = 29; bit >= 0; bit--) {
        int b = (x >> bit) & 1;
        int c = cnt[son[r2][b ^ 1]] - cnt[son[r1][b ^ 1]];
        if (c > 0) {
            ans |= 1 << bit;
            r1 = son[r1][b ^ 1];
            r2 = son[r2][b ^ 1];
        } else {
            r1 = son[r1][b];
            r2 = son[r2][b];
        }
    }
    return ans;
}

int main() {
    scanf("%d", &n);
    a.resize(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);
    newNode(); // empty node 0
    root.resize(n + 1);
    root[0] = 0;
    for (int i = 1; i <= n; i++) root[i] = insert(root[i - 1], a[i]);

    vector<int> L1(n + 1, 0), L2(n + 1, 0);
    vector<int> R1(n + 1, 0), R2(n + 1, 0);
    stack<int> st;
    for (int i = 1; i <= n; i++) {
        while (!st.empty() && a[st.top()] < a[i]) st.pop();
        if (!st.empty()) {
            L1[i] = st.top();
            st.pop();
            L2[i] = st.empty() ? 0 : st.top();
            st.push(L1[i]);
        }
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n; i >= 1; i--) {
        while (!st.empty() && a[st.top()] < a[i]) st.pop();
        if (!st.empty()) {
            R1[i] = st.top();
            st.pop();
            R2[i] = st.empty() ? 0 : st.top();
            st.push(R1[i]);
        }
        st.push(i);
    }

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        int l = L2[i] + 1;
        int r = R2[i] == 0 ? n : R2[i] - 1;
        if (l <= r) ans = max(ans, query(root[l - 1], root[r], a[i]));
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log V), Memory: O(n log V)
