#include <bits/stdc++.h>
using namespace std;

// Function to count number of 1 bits in x
int popcount(int x) {
    int cnt = 0;
    while (x) {
        cnt += x & 1;
        x >>= 1;
    }
    return cnt;
}

int main() {
    // Precompute first 500 good numbers
    vector<int> good;
    for (int x = 1; good.size() < 500; ++x) {
        if (popcount(x) % 2 == 1) {
            good.push_back(x);
        }
    }
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        cout << good[n - 1] << endl;
    }
    return 0;
}
