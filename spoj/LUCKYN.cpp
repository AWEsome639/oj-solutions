#include <bits/stdc++.h>
using namespace std;

// Bijective base-2: map n to a string of '4' and '7'
string lucky_number(int64_t n) {
    string res;
    while (n > 0) {
        n--; // bijective base-2
        res += (n % 2 ? '7' : '4');
        n /= 2;
    }
    reverse(res.begin(), res.end());
    return res;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int64_t n;
        scanf("%lld", &n);
        puts(lucky_number(n).c_str());
    }
    return 0;
}
