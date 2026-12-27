#include <bits/stdc++.h>
using namespace std;

// Function to count number of 1-bits in all numbers from 1 to N
int count_ones(int N) {
    int total = 0;
    for (int i = 1; i <= N; ++i) {
        int x = i;
        while (x) {
            total += (x & 1);
            x >>= 1;
        }
    }
    return total;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        cout << count_ones(N) << endl;
    }
    return 0;
}
