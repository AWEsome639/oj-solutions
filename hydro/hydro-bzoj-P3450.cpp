#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int n;
    scanf("%d", &n);
    char *s = new char[n + 2];
    scanf("%s", s);

    double ans = 0.0;
    double l = 0.0; // expected length of current comb suffix

    for (int i = 0; i < n; ++i) {
        if (s[i] == 'o') {
            ans += 2.0 * l + 1.0;
            l += 1.0;
        } else if (s[i] == 'x') {
            l = 0.0;
        } else { // '?'
            ans += (2.0 * l + 1.0) * 0.5;
            l = l * 0.5 + 0.5;
        }
    }

    printf("%.4f\n", ans);

    delete[] s;
    return 0;
}
