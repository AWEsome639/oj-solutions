#include <bits/stdc++.h>
using namespace std;

// PAIRS1 - Pairs of Integers? Count pairs with difference K

int main() {
    int N;
    long long K;
    cin >> N >> K;
    vector<long long> arr(N);
    unordered_set<long long> s;
    for (int i = 0; i < N; ++i) {
        cin >> arr[i];
        s.insert(arr[i]);
    }
    if (K == 0) {
        cout << 0 << endl;
        return 0;
    }
    int count = 0;
    for (int i = 0; i < N; ++i) {
        if (s.count(arr[i] + K)) ++count;
        if (s.count(arr[i] - K)) ++count;
    }
    // Each unordered pair is counted twice, so divide by 2
    cout << (count / 2) << endl;
    return 0;
}
