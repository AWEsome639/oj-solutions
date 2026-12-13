#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n;
    scanf("%lld", &n);
    bool ok;
    int r = n % 3;
    if (r == 0) ok = true;
    else if (r == 1) ok = (n >= 16);
    else ok = (n >= 8);
    printf(ok ? "TAK\n" : "NIE\n");
    return 0;
}
// Time: O(1), Memory: O(1)
