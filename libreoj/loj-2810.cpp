#include <bits/stdc++.h>
using namespace std;

const int MAXB = 651;
const int MAXS = 1301;

struct InnerBIT {
    vector<vector<int>> v;
    InnerBIT() : v(MAXB + 1, vector<int>(MAXS + 1, 0)) {}
    void add(int b, int s) {
        for (int x = b + 1; x <= MAXB; x += x & -x) {
            for (int y = s + 1; y <= MAXS; y += y & -y) v[x][y]++;
        }
    }
    int prefix(int b, int s) {
        if (s < 0) return 0;
        if (s >= MAXS) s = MAXS - 1;
        int res = 0;
        for (int x = b + 1; x > 0; x -= x & -x) {
            for (int y = s + 1; y > 0; y -= y & -y) res += v[x][y];
        }
        return res;
    }
    int rect(int bMax, int sMin) {
        int total = prefix(bMax, MAXS - 1);
        int le = prefix(bMax, sMin - 1);
        return total - le;
    }
};

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n), b(n), s(n);
    vector<int> freq(MAXS, 0);
    for (int i = 0; i < n; i++) {
        scanf("%d %d", &a[i], &b[i]);
        s[i] = a[i] + b[i];
        freq[s[i]]++;
    }
    vector<int> ord(n);
    for (int i = 0; i < n; i++) ord[i] = i;
    sort(ord.begin(), ord.end(), [&](int x, int y) { return a[x] < a[y]; });

    vector<int> worst(n, 0), best(n, 0);
    InnerBIT bitB;
    // B_i: descendants a_j<a_i, b_j<b_i, s_j > s_i-650
    for (int i = 0; i < n; ) {
        int j = i;
        while (j < n && a[ord[j]] == a[ord[i]]) j++;
        for (int k = i; k < j; k++) {
            int idx = ord[k];
            int t = s[idx] - 650;
            worst[idx] = bitB.rect(b[idx] - 1, t);
        }
        for (int k = i; k < j; k++) bitB.add(b[ord[k]], s[ord[k]]);
        i = j;
    }
    // A_i: all players with s_j > s_i-650 (exclude self)
    vector<int> pref(MAXS + 1, 0);
    for (int i = 0; i < MAXS; i++) pref[i + 1] = pref[i] + freq[i];
    for (int i = 0; i < n; i++) {
        int t = s[i] - 650;
        int le = (t < 0) ? 0 : (t >= MAXS ? n : pref[t + 1]);
        int A = n - le;
        if (s[i] > t) A--; // exclude self
        worst[i] = 1 + A - worst[i];
    }
    // best: strict dominators a_j>a_i, b_j>b_i
    InnerBIT bitBest;
    for (int i = n - 1; i >= 0; ) {
        int j = i;
        while (j >= 0 && a[ord[j]] == a[ord[i]]) j--;
        for (int k = j + 1; k <= i; k++) {
            int idx = ord[k];
            // count inserted with b > b[idx]
            int total = bitBest.rect(MAXB - 1, 0);
            int le = bitBest.rect(b[idx], 0);
            best[idx] = 1 + total - le;
        }
        for (int k = j + 1; k <= i; k++) bitBest.add(b[ord[k]], s[ord[k]]);
        i = j;
    }
    for (int i = 0; i < n; i++) printf("%d %d\n", best[i], worst[i]);
    return 0;
}
// Time: O(n log 651 log 1301), Memory: O(651*1301)
