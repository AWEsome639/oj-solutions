#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K;
    cin >> N >> K;
    int sum = 0;
    // Loop over all floors
    for (int i = 1; i <= N; ++i) {
        // Loop over all rooms on each floor
        for (int j = 1; j <= K; ++j) {
            // Room number is i*100 + j
            sum += i * 100 + j;
        }
    }
    cout << sum << endl;
    return 0;
}
