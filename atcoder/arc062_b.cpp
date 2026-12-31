#include <bits/stdc++.h>
using namespace std;

int main() {
    char s[100005];
    if (scanf("%100000s", s) != 1) return 0;
    long long score = 0, p = 0;
    for (int i = 1; s[i - 1]; i++) {
        // after turn i we need papers <= rocks, i.e. papers <= floor(i/2)
        if ((p + 1) * 2 <= i) {
            p++;
            if (s[i - 1] == 'g') score++;
        } else {
            if (s[i - 1] == 'p') score--;
        }
    }
    printf("%lld\n", score);
    return 0;
}
