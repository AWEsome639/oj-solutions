#include <bits/stdc++.h>
using namespace std;

// BRODOVI - BRODOVI
// Find minimum number of ships with fixed period covering all given days

int main() {
    int N;
    cin >> N;
    vector<int> days(N);
    for (int i = 0; i < N; ++i) {
        cin >> days[i];
        days[i]--; // subtract 1 from every day
    }
    vector<int> periods; // selected periods
    for (int i = 1; i < N; ++i) {
        int x = days[i];
        bool divisible = false;
        for (int p : periods) {
            if (x % p == 0) {
                divisible = true;
                break;
            }
        }
        if (!divisible) {
            periods.push_back(x);
        }
    }
    cout << periods.size() << endl;
    return 0;
}
