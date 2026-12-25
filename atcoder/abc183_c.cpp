#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    long long K;
    cin >> N >> K;

    // Read T matrix
    vector<vector<int>> T(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            cin >> T[i][j];

    // Prepare cities to permute (excluding city 1, which is index 0)
    vector<int> cities;
    for (int i = 1; i < N; ++i)
        cities.push_back(i);

    int ans = 0;
    do {
        long long sum = 0;
        int prev = 0; // start from city 0
        for (int i = 0; i < (int)cities.size(); ++i) {
            int next = cities[i];
            sum += T[prev][next];
            prev = next;
        }
        sum += T[prev][0]; // return to city 0

        if (sum == K)
            ++ans;
    } while (next_permutation(cities.begin(), cities.end()));

    cout << ans << '\n';
    return 0;
}
