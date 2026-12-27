#include <bits/stdc++.h>
// LCPC12A - substrings divisible by 2
// For each test case, count substrings ending at even digits

using namespace std;

int main() {
    int T;
    cin >> T;
    for(int kase = 1; kase <= T; ++kase) {
        string S;
        cin >> S;
        int L = S.size();
        long long D = 0;
        for(int i = 0; i < L; ++i) {
            char c = S[i];
            if((c - '0') % 2 == 0) {
                D += i + 1;
            }
        }
        long long total = 1LL * L * (L + 1) / 2;
        long long N = total - D;
        cout << kase << ". " << D << " " << N << endl;
    }
    return 0;
}
