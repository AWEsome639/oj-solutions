#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K;
    cin >> N >> K;
    // If N is divisible by K, everyone gets the same number
    // Otherwise, the difference is 1 (some get one more)
    int diff = (N % K == 0) ? 0 : 1;
    cout << diff << endl;
    return 0;
}
