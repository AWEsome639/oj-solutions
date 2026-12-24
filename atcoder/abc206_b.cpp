#include <bits/stdc++.h>
using namespace std;

// Function to check if sum of first x natural numbers >= N
bool enough(long long x, long long N) {
    // sum = x * (x + 1) / 2
    return x * (x + 1) / 2 >= N;
}

int main() {
    long long N;
    cin >> N;

    // Binary search for minimal x such that x*(x+1)/2 >= N
    long long left = 1, right = 2e9; // right is large enough for N up to 1e9
    while (left < right) {
        long long mid = left + (right - left) / 2;
        if (enough(mid, N)) {
            right = mid;
        } else {
            left = mid + 1;
        }
    }
    cout << left << endl;
    return 0;
}
