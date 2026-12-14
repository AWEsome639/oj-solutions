#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<long long> w(n + 1), s(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &w[i]);
    const long long INF = (long long)4e18;
    for (int i = 0; i <= n; i++) s[i] = INF;
    s[1] = w[1];
    for (int v = 2; v <= n; v++) {
        s[v] = s[v - 1] + w[v];
        for (int a = 2; (long long)a * a <= v; a++) {
            if (v % a == 0) {
                int b = v / a;
                s[v] = min(s[v], s[a] + s[b] + w[v]);
            }
        }
    }
    for (int i = 1; i <= n; i++) printf("%lld\n", s[i]);
    return 0;
}
// Time: O(n sqrt n), Memory: O(n)
