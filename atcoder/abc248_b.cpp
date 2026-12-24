#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input values
    long long A, B, K;
    cin >> A >> B >> K;

    // If already enough slimes, no shout needed
    if (A >= B) {
        cout << 0 << endl;
        return 0;
    }

    // Count the number of shouts needed
    int cnt = 0;
    long long cur = A;
    while (cur < B) {
        cur *= K;
        ++cnt;
    }
    cout << cnt << endl;
    return 0;
}
