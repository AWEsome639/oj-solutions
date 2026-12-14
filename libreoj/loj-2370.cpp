#include <bits/stdc++.h>
using namespace std;
const int MAXS = 100005;
struct Party { int a, id; };
int main() {
    int n;
    scanf("%d", &n);
    vector<Party> p(n);
    int T = 0;
    for (int i = 0; i < n; i++) { scanf("%d", &p[i].a); p[i].id = i + 1; T += p[i].a; }
    sort(p.begin(), p.end(), [](const Party &x, const Party &y) { return x.a > y.a; });
    vector<bitset<MAXS> > snap(n + 1);
    snap[0][0] = 1;
    int bestSum = -1, bestIdx = -1;
    for (int i = 0; i < n; i++) {
        snap[i + 1] = snap[i] | (snap[i] << p[i].a);
        int cap = T / 2 + p[i].a;
        if (cap > T) cap = T;
        for (int s = cap; s * 2 > T; s--) {
            if (snap[i + 1][s]) {
                if (s > bestSum) { bestSum = s; bestIdx = i; }
                break;
            }
        }
    }
    vector<int> ans;
    if (bestIdx >= 0) {
        int s = bestSum;
        for (int j = bestIdx; j >= 0; j--) {
            if (s >= p[j].a && snap[j][s - p[j].a]) {
                ans.push_back(p[j].id);
                s -= p[j].a;
            }
        }
    }
    printf("%d\n", (int)ans.size());
    for (size_t i = 0; i < ans.size(); i++) printf("%d%c", ans[i], i + 1 == ans.size() ? '\n' : ' ');
    return 0;
}
// Time: O(n*T/64 + n*T), Memory: O(n*T/64)
