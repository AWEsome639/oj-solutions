#include <bits/stdc++.h>
using namespace std;

// Function to compute sum of digits of n
int sum_digits(int n) {
    int res = 0;
    while (n > 0) {
        res += n % 10;
        n /= 10;
    }
    return res;
}

int main() {
    int A, B;
    cin >> A >> B;
    int sa = sum_digits(A);
    int sb = sum_digits(B);
    cout << max(sa, sb) << endl;
    return 0;
}
