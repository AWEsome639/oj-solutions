#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, K;
    cin >> N >> K;
    // has_snack[i] is true if Snuke i+1 has at least one snack
    vector<bool> has_snack(N, false);
    for (int i = 0; i < K; ++i) {
        int d;
        cin >> d;
        for (int j = 0; j < d; ++j) {
            int a;
            cin >> a;
            has_snack[a - 1] = true;
        }
    }
    // Count Snukes with no snacks
    int cnt = 0;
    for (int i = 0; i < N; ++i) {
        if (!has_snack[i]) ++cnt;
    }
    cout << cnt << endl;
    return 0;
}
