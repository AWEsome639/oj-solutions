#include <bits/stdc++.h>
using namespace std;

// Function to compute squared distance between two points
long long dist2(pair<int,int> a, pair<int,int> b) {
    long long dx = a.first - b.first;
    long long dy = a.second - b.second;
    return dx*dx + dy*dy;
}

int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N, K;
    cin >> N >> K;
    vector<int> A(K);
    for(int i=0; i<K; ++i) {
        cin >> A[i];
        --A[i]; // 0-based index
    }
    vector<pair<int,int>> pos(N);
    for(int i=0; i<N; ++i) {
        cin >> pos[i].first >> pos[i].second;
    }

    // For each person, find the minimal squared distance to any light holder
    long long max_d2 = 0;
    for(int i=0; i<N; ++i) {
        long long min_d2 = LLONG_MAX;
        for(int j=0; j<K; ++j) {
            int idx = A[j];
            long long d2 = dist2(pos[i], pos[idx]);
            if(d2 < min_d2) min_d2 = d2;
        }
        if(min_d2 > max_d2) max_d2 = min_d2;
    }

    // Output the square root of max_d2 with sufficient precision
    cout << fixed << setprecision(15) << sqrt((double)max_d2) << '\n';
    return 0;
}
