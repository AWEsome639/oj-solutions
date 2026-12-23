#include <bits/stdc++.h>
using namespace std;
int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;
    vector<int> P(N);
    for (int i = 0; i < N; ++i) scanf("%d", &P[i]);
    sort(P.rbegin(), P.rend());
    long long D = 0;
    vector<int> gaps;
    for (int i = 0; i < N; i += 2) {
        int g = P[i] - P[i + 1];
        D += g;
        gaps.push_back(g);
    }
    if (D <= 0) { printf("-1\n"); return 0; }
    sort(gaps.begin(), gaps.end());
    long long lost = 0;
    int cnt = 0;
    for (int g : gaps) {
        if (D - 2 * (lost + g) > 0) {
            lost += g;
            ++cnt;
        } else break;
    }
    printf("%d\n", cnt);
    return 0;
}
