#include <bits/stdc++.h>
using namespace std;
int main() {
    int T; scanf("%d", &T);
    while (T--) {
        int n; scanf("%d", &n);
        vector<int> a(2 * n + 1);
        vector<int> first(n + 1, 0), second(n + 1, 0);
        for (int i = 1; i <= 2 * n; i++) {
            scanf("%d", &a[i]);
            if (first[a[i]] == 0) first[a[i]] = i; else second[a[i]] = i;
        }
        // s[i] = parity of number of dividers at positions <= i
        // constraint for type t: s[second[t]-1] != s[first[t]-1]
        vector<int> endType(2 * n + 1, 0);
        for (int t = 1; t <= n; t++) endType[second[t] - 1] = t;
        vector<int> s(2 * n + 1, 0);
        vector<int> divs;
        for (int i = 1; i <= 2 * n - 1; i++) {
            int t = endType[i];
            if (t != 0) {
                int need = 1 - s[first[t] - 1];
                if (need != s[i - 1]) { s[i] = need; divs.push_back(i); }
                else s[i] = s[i - 1];
            } else s[i] = s[i - 1];
        }
        printf("%d\n", (int)divs.size());
        for (size_t k = 0; k < divs.size(); k++) printf("%d%c", divs[k], k + 1 == divs.size() ? '\n' : ' ');
        if (divs.empty()) printf("\n");
    }
    return 0;
}
