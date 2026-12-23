#include <bits/stdc++.h>
using namespace std;

// Returns the total number of 1 bits among the 32-bit patterns 0..n.
long long totalOnesUpTo(unsigned int n) {
    unsigned long long cnt = (unsigned long long)n + 1ULL;
    long long total = 0;

    for (int bit = 0; bit < 32; ++bit) {
        unsigned long long block = 1ULL << (bit + 1);
        unsigned long long half = 1ULL << bit;

        unsigned long long full = cnt / block;
        unsigned long long rem = cnt % block;

        total += (long long)(full * half);
        if (rem > half) {
            total += (long long)(rem - half);
        }
    }

    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long A, B;
        cin >> A >> B;

        unsigned int ua = (unsigned int)A;
        unsigned int ub = (unsigned int)B;

        long long answer = 0;

        if (A >= 0) {
            answer = totalOnesUpTo(ub);
            if (A > 0) {
                answer -= totalOnesUpTo(ua - 1U);
            }
        } else if (B < 0) {
            answer = totalOnesUpTo(ub);
            answer -= totalOnesUpTo(ua - 1U);
        } else {
            answer = totalOnesUpTo(0xFFFFFFFFu) - totalOnesUpTo(ua - 1U);
            answer += totalOnesUpTo(ub);
        }

        cout << answer << '\n';
    }

    return 0;
}
