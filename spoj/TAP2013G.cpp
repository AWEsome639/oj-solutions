#include <bits/stdc++.h>
using namespace std;
int main() {
    int S;
    if (scanf("%d", &S) != 1) return 0;
    vector<long long> Q(S), N(S);
    for (int i = 0; i < S; ++i) scanf("%lld", &Q[i]);
    for (int i = 0; i < S; ++i) scanf("%lld", &N[i]);
    sort(Q.begin(), Q.end());
    sort(N.begin(), N.end());
    int i = 0, j = 0, wins = 0;
    while (i < S && j < S) {
        if (N[j] > Q[i]) { ++wins; ++i; ++j; }
        else ++j;
    }
    printf("%d\n", wins);
    return 0;
}
