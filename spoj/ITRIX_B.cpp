#include <bits/stdc++.h>
using namespace std;

// Lucky digits in order
const char lucky_digits[4] = {'2', '3', '5', '7'};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        string res;
        // Bijective base-4: decrement n first
        while (n > 0) {
            n--; // shift to 0-based
            int digit = n % 4;
            res += lucky_digits[digit];
            n /= 4;
        }
        reverse(res.begin(), res.end());
        cout << res << '\n';
    }
    return 0;
}
