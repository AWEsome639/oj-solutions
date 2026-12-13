#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> a, b;
bool valid(const vector<int>& p) {
    vector<int> cnt(n + 1, 0);
    for (int i = 0; i < n; i++) {
        if (p[i] < 1 || p[i] > n) return false;
        if (++cnt[p[i]] > 1) return false;
    }
    int da = 0, db = 0;
    for (int i = 0; i < n; i++) {
        if (p[i] != a[i]) da++;
        if (p[i] != b[i]) db++;
    }
    return da == 1 && db == 1;
}
void print(const vector<int>& p) {
    for (int i = 0; i < n; i++) printf("%d%c", p[i], i + 1 == n ? '\n' : ' ');
}
int main() {
    scanf("%d", &n);
    a.resize(n); b.resize(n);
    for (int i = 0; i < n; i++) scanf("%d", &a[i]);
    for (int i = 0; i < n; i++) scanf("%d", &b[i]);
    vector<int> d;
    for (int i = 0; i < n; i++) if (a[i] != b[i]) d.push_back(i);
    vector<int> base = a;
    if (d.size() == 1) {
        vector<int> cnt(n + 1, 0);
        for (int i = 0; i < n; i++) if (i != d[0]) cnt[base[i]]++;
        int miss = 1;
        while (cnt[miss]) miss++;
        base[d[0]] = miss;
        if (valid(base)) { print(base); return 0; }
    } else if (d.size() == 2) {
        int i = d[0], j = d[1];
        vector<int> c1 = base;
        c1[i] = b[i]; c1[j] = a[j];
        if (valid(c1)) { print(c1); return 0; }
        vector<int> c2 = base;
        c2[i] = a[i]; c2[j] = b[j];
        if (valid(c2)) { print(c2); return 0; }
    }
    return 0;
}
// Time: O(n), Memory: O(n)
