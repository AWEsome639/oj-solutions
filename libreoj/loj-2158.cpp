#include <bits/stdc++.h>
using namespace std;
// POI 2011 Shift: operations a (last -> front), b (third -> front), output blocks ka/kb
static const int MAXN = 2005;
int n;
int a[MAXN], p[MAXN], Mv;
vector<pair<int,int>> raw; // {cnt, type: 0=a, 1=b}
inline int Now(int x, int v) {
    v %= n; x += v;
    if (x <= 0) x += n;
    if (x > n) x -= n;
    return x;
}
inline int Where(int x) { return Now(p[x], Mv); }
inline void Move_A(int x) { Mv += x; }
inline void Move_B(int x) {
    int pos1 = Now(1, -Mv), pos2 = Now(2, -Mv), pos3 = Now(3, -Mv);
    if (x == 1) {
        int t = a[pos3]; a[pos3] = a[pos2]; a[pos2] = a[pos1]; a[pos1] = t;
    } else {
        int t = a[pos1]; a[pos1] = a[pos2]; a[pos2] = a[pos3]; a[pos3] = t;
    }
    p[a[pos1]] = pos1; p[a[pos2]] = pos2; p[a[pos3]] = pos3;
}
inline void rec(int cnt, int tp) { raw.push_back({cnt, tp}); }
void Solve(int idx) {
    if (p[idx] == Now(p[1], idx - 1)) return;
    if (Where(idx) != 1) {
        int c = n - Where(idx) + 1;
        Move_A(c); rec(c, 0);
    }
    while (Where(idx - 1) < n - 1) {
        Move_A(2); Move_B(1);
        rec(2, 0); rec(1, 1);
    }
    if (Where(idx - 1) == n - 1) {
        Move_A(1); Move_B(2);
        rec(1, 0); rec(2, 1);
    }
}
int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; i++) { scanf("%d", &a[i]); p[a[i]] = i; }
    Mv = 0;
    if (n == 1) { puts("0"); return 0; }
    if (n == 2) {
        if (a[1] == 1) puts("0");
        else puts("1\n1a");
        return 0;
    }
    for (int i = 2; i < n - 1; i++) Solve(i);
    if ((n & 1) && Now(p[1], n - 2) != p[n - 1]) { puts("NIE DA SIE"); return 0; }
    if (Now(p[1], n - 2) != p[n - 1]) {
        while (Now(p[n - 1], 1) != p[n]) {
            if (Where(n - 1) != 1) {
                int c = n - Where(n - 1) + 1;
                Move_A(c); rec(c, 0);
            }
            Move_B(2); rec(2, 1);
        }
    }
    if (Where(1) != 1) {
        int c = n - Where(1) + 1;
        Move_A(c); rec(c, 0);
    }
    // normalize output blocks
    vector<pair<int,int>> st;
    for (auto &bk : raw) {
        int c = bk.first, tp = bk.second;
        c %= (tp == 0 ? n : 3);
        if (c == 0) continue;
        st.push_back({c, tp});
        while (st.size() >= 2 && st[st.size()-1].second == st[st.size()-2].second) {
            int t2 = st.back().second;
            int s = st.back().first + st[st.size()-2].first;
            st.pop_back(); st.pop_back();
            s %= (t2 == 0 ? n : 3);
            if (s != 0) st.push_back({s, t2});
        }
    }
    if (st.empty()) { puts("0"); return 0; }
    printf("%d\n", (int)st.size());
    for (size_t i = 0; i < st.size(); i++) {
        printf("%d%c%c", st[i].first, st[i].second ? 'b' : 'a', i + 1 == st.size() ? '\n' : ' ');
    }
    return 0;
}
