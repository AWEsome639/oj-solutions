#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K, A;
    cin >> N >> K >> A;
    // The person who gets the last card:
    // (A + K - 1 - 1) % N + 1 = (A + K - 2) % N + 1
    int ans = (A + K - 2) % N + 1;
    cout << ans << endl;
    return 0;
}
