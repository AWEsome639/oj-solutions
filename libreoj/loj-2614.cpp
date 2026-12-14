#include <bits/stdc++.h>
using namespace std;

int main() {
    for (int q = 0; q < 5; ++q) {
        static char buf[305];
        if (scanf("%300s", buf) != 1) break;
        string s = buf;
        size_t z = s.find_first_not_of('0');
        s = (z == string::npos) ? string("0") : s.substr(z);

        const int tab[5] = {1, 1, 2, 6, 4};   /* last non-zero digit of 0!..4! */
        const int p2[4] = {1, 2, 4, 8};       /* 2^k mod 10 */

        int ans = 1;
        while (s != "0") {
            /* divide by 5, keep remainder */
            string q2;
            q2.reserve(s.size());
            int rem = 0;
            for (size_t i = 0; i < s.size(); ++i) {
                rem = rem * 10 + (s[i] - '0');
                q2 += (char)('0' + rem / 5);
                rem %= 5;
            }
            int mod4 = 0;
            for (size_t i = 0; i < q2.size(); ++i) mod4 = (mod4 * 10 + (q2[i] - '0')) % 4;

            ans = ans * tab[rem] % 10;
            ans = ans * p2[mod4] % 10;

            size_t z2 = q2.find_first_not_of('0');
            s = (z2 == string::npos) ? string("0") : q2.substr(z2);
        }
        printf("%d\n", ans % 10);
    }
    return 0;
}
