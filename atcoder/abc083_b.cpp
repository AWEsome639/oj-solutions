#include <bits/stdc++.h>
using namespace std;

// Function to compute the sum of digits of x
int digit_sum(int x) {
    int res = 0;
    while (x > 0) {
        res += x % 10;
        x /= 10;
    }
    return res;
}

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    int total = 0;
    for (int i = 1; i <= N; ++i) {
        int s = digit_sum(i);
        if (s >= A && s <= B) {
            total += i;
        }
    }
    cout << total << endl;
    return 0;
}
