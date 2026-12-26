#include <bits/stdc++.h>
using namespace std;

// Check if N can be written as a product of two integers between 1 and 9
int main() {
    int N;
    cin >> N;
    // Try all pairs (a, b) where 1 <= a, b <= 9
    for (int a = 1; a <= 9; ++a) {
        for (int b = 1; b <= 9; ++b) {
            if (a * b == N) {
                cout << "Yes" << endl;
                return 0;
            }
        }
    }
    cout << "No" << endl;
    return 0;
}
