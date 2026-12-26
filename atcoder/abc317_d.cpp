#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<long long> flip;
    vector<int> seats;
    long long totalSeats = 0, wonSeats = 0;
    for (int i = 0; i < N; ++i) {
        long long X, Y;
        int Z;
        cin >> X >> Y >> Z;
        totalSeats += Z;
        if (X > Y) {
            wonSeats += Z;
        } else {
            flip.push_back((Y - X + 1) / 2);
            seats.push_back(Z);
        }
    }
    long long needSeatsLL = totalSeats / 2 + 1 - wonSeats;
    if (needSeatsLL <= 0) {
        cout << 0 << '\n';
        return 0;
    }
    int need = (int)needSeatsLL;
    const long long INF = (1LL << 62);
    vector<long long> dp(need + 1, INF);
    dp[0] = 0;
    for (size_t k = 0; k < flip.size(); ++k) {
        int z = seats[k];
        long long cost = flip[k];
        for (int s = need - 1; s >= 0; --s) {
            if (dp[s] == INF) continue;
            int ns = min(need, s + z);
            if (dp[s] + cost < dp[ns]) dp[ns] = dp[s] + cost;
        }
    }
    cout << dp[need] << '\n';
    return 0;
}
