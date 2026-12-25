#include <bits/stdc++.h>
using namespace std;

// Function to count the number of digits in n
int digit_count(long long n) {
    int cnt = 0;
    do {
        cnt++;
        n /= 10;
    } while (n > 0);
    return cnt;
}

int main() {
    long long A, B, X;
    cin >> A >> B >> X;

    long long left = 0, right = 1000000000LL;
    long long ans = 0;

    while (left <= right) {
        long long mid = (left + right) / 2;
        __int128 price = (__int128)A * mid + (__int128)B * digit_count(mid);
        if (price <= X) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    cout << ans << endl;
    return 0;
}
