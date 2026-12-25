#include <bits/stdc++.h>
using namespace std;

// Number of periods: 5 days * 2 periods = 10
const int PERIODS = 10;

int main() {
    int N;
    cin >> N;
    vector<bitset<PERIODS>> shop_open(N);
    for (int i = 0; i < N; ++i) {
        bitset<PERIODS> b;
        for (int j = 0; j < PERIODS; ++j) {
            int x;
            cin >> x;
            b[j] = x;
        }
        shop_open[i] = b;
    }
    vector<vector<int>> P(N, vector<int>(PERIODS + 1));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j <= PERIODS; ++j) {
            cin >> P[i][j];
        }
    }

    int max_profit = INT_MIN;
    // Try all non-empty subsets of periods (1..1023)
    for (int mask = 1; mask < (1 << PERIODS); ++mask) {
        bitset<PERIODS> joisino(mask);
        int profit = 0;
        for (int i = 0; i < N; ++i) {
            // Count number of periods both are open
            int cnt = (shop_open[i] & joisino).count();
            profit += P[i][cnt];
        }
        max_profit = max(max_profit, profit);
    }
    cout << max_profit << endl;
    return 0;
}
