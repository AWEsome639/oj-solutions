#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct BIT {
    int n; vector<int> t;
    BIT(int n): n(n), t(n + 1, 0) {}
    void add(int i) { for (; i <= n; i += i & -i) t[i]++; }
    int sum(int i) const { int s = 0; for (; i > 0; i -= i & -i) s += t[i]; return s; }
};
int main() {
    static char buf[200005];
    if (scanf("%s", buf) != 1) return 0;
    string S(buf);
    int n = (int)S.size();
    vector<vector<int>> pos(26);
    for (int i = 0; i < n; i++) pos[S[i] - 'a'].push_back(i + 1);
    int odd = 0;
    for (int c = 0; c < 26; c++) if (pos[c].size() % 2) odd++;
    if (odd > 1) { puts("-1"); return 0; }
    vector<int> L(26, 0), R(26, -1);
    for (int c = 0; c < 26; c++) R[c] = (int)pos[c].size() - 1;
    vector<int> target(n + 1, 0);
    vector<char> used(n + 1, 0);
    int leftT = 1, rightT = n, midT = (n + 1) / 2;
    for (int i = 1; i <= n; i++) {
        if (used[i]) continue;
        int c = S[i - 1] - 'a';
        L[c]++; // consume i (front occurrence)
        if (L[c] <= R[c]) {
            int j = pos[c][R[c]--];
            used[j] = 1;
            target[i] = leftT++;
            target[j] = rightT--;
        } else {
            target[i] = midT;
        }
    }
    BIT bit(n);
    ll inv = 0;
    for (int i = 1; i <= n; i++) {
        int smallerOrEqual = bit.sum(target[i]);
        inv += (ll)(i - 1 - smallerOrEqual);
        bit.add(target[i]);
    }
    printf("%lld\n", inv);
    return 0;
}
