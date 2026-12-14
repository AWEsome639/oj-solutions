#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> a;
vector<int> prevGreater, nextSmaller;
vector<int> seg;
void upd(int p, int l, int r, int idx) {
    if (l == r) { seg[p] = 1; return; }
    int mid = (l + r) / 2;
    if (idx <= mid) upd(p*2, l, mid, idx);
    else upd(p*2+1, mid+1, r, idx);
    seg[p] = seg[p*2] + seg[p*2+1];
}
int qryRight(int p, int l, int r, int ql, int qr) {
    if (qr < l || r < ql || seg[p] == 0) return -1;
    if (l == r) return l;
    int mid = (l + r) / 2;
    int res = qryRight(p*2+1, mid+1, r, ql, qr);
    if (res != -1) return res;
    return qryRight(p*2, l, mid, ql, qr);
}
int main() {
    scanf("%d", &n);
    a.resize(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    prevGreater.assign(n, -1);
    nextSmaller.assign(n, n);
    stack<int> st;
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] <= a[i]) st.pop();
        if (!st.empty()) prevGreater[i] = st.top();
        st.push(i);
    }
    while (!st.empty()) st.pop();
    for (int i = n - 1; i >= 0; i--) {
        while (!st.empty() && a[st.top()] >= a[i]) st.pop();
        if (!st.empty()) nextSmaller[i] = st.top();
        st.push(i);
    }
    seg.assign(4 * n, 0);
    vector<pair<int,int>> ord;
    for (int r = 0; r < n; r++) ord.push_back({prevGreater[r], r});
    sort(ord.begin(), ord.end());
    int ans = 0, l = 0, ptr = 0;
    while (l < n) {
        while (ptr < n && ord[ptr].first < l) {
            upd(1, 0, n-1, ord[ptr].second);
            ptr++;
        }
        int R = nextSmaller[l] - 1;
        int j = qryRight(1, 0, n-1, l, R);
        if (j == -1) j = l;
        ans++;
        l = j + 1;
    }
    printf("%d\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
