#include <bits/stdc++.h>
// ASCII only comments
using namespace std;

int main() {
    int N;
    cin >> N;
    // Find all divisors j of N where 1 <= j <= 9
    vector<int> divisors;
    for (int j = 1; j <= 9; ++j) {
        if (N % j == 0) {
            divisors.push_back(j);
        }
    }
    string res;
    for (int i = 0; i <= N; ++i) {
        char c = '-';
        for (int j : divisors) {
            int d = N / j;
            if (i % d == 0) {
                c = '0' + j;
                break; // smallest j
            }
        }
        res += c;
    }
    cout << res << endl;
    return 0;
}
