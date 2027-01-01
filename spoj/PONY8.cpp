#include <bits/stdc++.h>
using namespace std;

// Mega string: concatenate positive integers whose decimal digits contain
// no '5', in natural order. Return the digit at 0-based index K.
// Digits allowed: 0,1,2,3,4,6,7,8,9 (base 9 map); leading digit: 1,2,3,4,6,7,8,9.

static const char H[] = "12346789"; // 8 leading options
static const char L[] = "012346789"; // 9 remaining options

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        unsigned long long K;
        scanf("%llu", &K);

        int d = 1;
        __int128 pow9 = 1; // 9^(d-1)
        while (true) {
            __int128 cnt = (__int128)8 * pow9;
            __int128 seg = (__int128)d * cnt; // chars in this digit-length block
            if ((__int128)K < seg) break;
            K -= (unsigned long long)seg;
            d++;
            pow9 *= 9;
        }

        unsigned long long q = K / (unsigned long long)d; // number index in block
        int p = (int)(K % (unsigned long long)d);         // digit inside number

        unsigned long long p9 = (unsigned long long)pow9;
        int a = (int)(q / p9);
        unsigned long long r = q % p9;

        string num;
        num.push_back(H[a]);
        string rem;
        for (int i = 0; i < d - 1; i++) {
            rem.push_back(L[r % 9]);
            r /= 9;
        }
        reverse(rem.begin(), rem.end());
        num += rem;

        printf("%c\n", num[p]);
    }
    return 0;
}
