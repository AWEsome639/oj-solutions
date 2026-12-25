#include <bits/stdc++.h>
using namespace std;

// Function to count the number of positive divisors of n
int count_divisors(int n) {
    int cnt = 0;
    for (int i = 1; i * i <= n; ++i) {
        if (n % i == 0) {
            cnt += 2; // i and n/i
            if (i * i == n) cnt -= 1; // perfect square, don't double count
        }
    }
    return cnt;
}

int main() {
    int N;
    cin >> N;
    int ans = 0;
    for (int i = 1; i <= N; i += 2) { // only odd numbers
        if (count_divisors(i) == 8) {
            ++ans;
        }
    }
    cout << ans << endl;
    return 0;
}
