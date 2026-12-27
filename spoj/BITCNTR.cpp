#include <bits/stdc++.h>
using namespace std;

// Function to count number of 1's in binary representation
int bit_count(int n) {
    int cnt = 0;
    while (n) {
        cnt += n & 1;
        n >>= 1;
    }
    return cnt;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        cout << bit_count(n) << '\n';
    }
    return 0;
}
