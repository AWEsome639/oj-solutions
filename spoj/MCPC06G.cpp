#include <bits/stdc++.h>
using namespace std;

// Compute a^n using __int128
__int128 power(int a, int n) {
    __int128 res = 1;
    for (int i = 0; i < n; ++i) res *= a;
    return res;
}

// Compute floor(B^{1/N}) for integer B, N >= 2, B >= 1
int int_nth_root(int B, int N) {
    int low = 0, high = min(B, 1000) + 1;
    while (low < high) {
        int mid = (low + high + 1) / 2;
        __int128 val = power(mid, N);
        if (val <= B)
            low = mid;
        else
            high = mid - 1;
    }
    return low;
}

int main() {
    int B, N;
    while (cin >> B >> N, B || N) {
        if (N == 1) {
            cout << B << '\n';
            continue;
        }
        int a = int_nth_root(B, N);
        __int128 pa = power(a, N);
        __int128 pa1 = power(a + 1, N);
        __int128 diff_a = pa > B ? pa - B : B - pa;
        __int128 diff_a1 = pa1 > B ? pa1 - B : B - pa1;
        if (diff_a1 < diff_a)
            cout << a + 1 << '\n';
        else
            cout << a << '\n';
    }
    return 0;
}
