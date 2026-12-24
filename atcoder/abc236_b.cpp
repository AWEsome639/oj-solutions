#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    vector<int> cnt(N + 1, 0); // Count occurrences for each number 1..N
    for (int i = 0; i < 4 * N - 1; ++i) {
        int a;
        cin >> a;
        cnt[a]++;
    }
    // The missing card is the one whose count is less than 4
    for (int i = 1; i <= N; ++i) {
        if (cnt[i] < 4) {
            cout << i << endl;
            break;
        }
    }
    return 0;
}
