#include <bits/stdc++.h>
// ASCII only comments

using namespace std;

// Fast output for __int128
void print128(__int128 x) {
    if (x == 0) {
        putchar('0');
        return;
    }
    char buf[50];
    int pos = 0;
    if (x < 0) {
        putchar('-');
        x = -x;
    }
    while (x) {
        buf[pos++] = '0' + x % 10;
        x /= 10;
    }
    for (int i = pos - 1; i >= 0; --i)
        putchar(buf[i]);
}

int main() {
    int T;
    cin >> T;
    vector<int> Ns(T);
    int maxN = 0;
    for (int i = 0; i < T; ++i) {
        cin >> Ns[i];
        if (Ns[i] > maxN) maxN = Ns[i];
    }

    // DP arrays: a = end with 2, b = end with 4, c = end with 6
    vector<__int128> a(maxN + 1), b(maxN + 1), c(maxN + 1);
    a[1] = 1;
    b[1] = 1;
    c[1] = 1;
    for (int n = 2; n <= maxN; ++n) {
        a[n] = a[n-1] + b[n-1];         // can come from 2 or 4
        b[n] = a[n-1] + b[n-1] + c[n-1];// can come from 2,4,6
        c[n] = b[n-1] + c[n-1];         // can come from 4 or 6
    }

    for (int i = 0; i < T; ++i) {
        __int128 ans = a[Ns[i]] + b[Ns[i]] + c[Ns[i]];
        print128(ans);
        putchar('\n');
    }
    return 0;
}
