#include <bits/stdc++.h>
using namespace std;

struct Pat {
    string s;
    vector<int> ov;
    int id;
};

vector<int> overlaps(const string &p, int n) {
    int L = (int)p.size();
    vector<int> fail(L, 0);
    for (int i = 1; i < L; ++i) {
        int k = fail[i - 1];
        while (k && p[k] != p[i]) k = fail[k - 1];
        if (p[k] == p[i]) ++k;
        fail[i] = k;
    }
    vector<int> res;
    int thr = 2 * L - n;
    int k = fail[L - 1];
    while (k > 0) {
        if (k >= thr) res.push_back(k);
        k = fail[k - 1];
    }
    sort(res.begin(), res.end(), greater<int>());
    res.push_back(0);
    return res;
}

int main() {
    int n, s;
    scanf("%d %d", &n, &s);
    vector<Pat> a(s);
    for (int i = 0; i < s; ++i) {
        char buf[100005];
        scanf("%s", buf);
        a[i].s = buf;
        a[i].ov = overlaps(a[i].s, n);
        a[i].id = i;
    }
    stable_sort(a.begin(), a.end(), [](const Pat &x, const Pat &y) {
        return x.ov < y.ov;
    });
    for (const auto &p : a) printf("%s\n", p.s.c_str());
    return 0;
}
