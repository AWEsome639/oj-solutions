#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    // Try all numbers with same digits from 1 to 9
    for (int d = 1; d <= 9; ++d) {
        int x = d * 100 + d * 10 + d;
        if (x >= N) {
            cout << x << endl;
            break;
        }
    }
    return 0;
}
