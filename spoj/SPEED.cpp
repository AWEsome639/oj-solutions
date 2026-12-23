#include <bits/stdc++.h>
using namespace std;

long long gcd_ll(long long a, long long b) {
    if (a < 0) a = -a;
    if (b < 0) b = -b;
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;

    while (T--) {
        long long s1, s2;
        cin >> s1 >> s2;

        long long diff = s1 - s2;
        if (diff < 0) diff = -diff;

        long long g = gcd_ll(s1, s2);
        long long answer = diff / g;

        cout << answer << '\n';
    }

    return 0;
}
