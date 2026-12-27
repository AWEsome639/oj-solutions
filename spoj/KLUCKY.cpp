#include <bits/stdc++.h>
using namespace std;

// Lucky number: for given n, interpret its binary as base-5 digits (0/1), then multiply by 5
int lucky_number(int n) {
    int res = 0, pow5 = 1;
    while (n) {
        if (n & 1) res += pow5;
        pow5 *= 5;
        n >>= 1;
    }
    return res * 5;
}

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        int n;
        scanf("%d", &n);
        printf("%d\n", lucky_number(n));
    }
    return 0;
}
