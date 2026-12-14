#include <bits/stdc++.h>
using namespace std;

int main() {
    long long d, m, w;
    long long i, j, k;
    scanf("%lld %lld %lld", &d, &m, &w);
    scanf("%lld %lld %lld", &i, &j, &k);
    long long elapsed = (k - 1) * m * d + (j - 1) * d + (i - 1);
    long long rem = elapsed % w;
    printf("%c\n", (char)('a' + rem));
    return 0;
}
// Time: O(1), Memory: O(1)
