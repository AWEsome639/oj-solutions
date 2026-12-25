#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N, M;
    cin >> N >> M;
    // Initialize all bits to 1 (all foods are possible)
    int all_like = (1 << M) - 1;
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        int person_like = 0;
        for (int j = 0; j < K; ++j) {
            int a;
            cin >> a;
            // Set the (a-1)-th bit
            person_like |= (1 << (a - 1));
        }
        // Intersection with previous people
        all_like &= person_like;
    }
    // Count number of set bits (foods liked by all)
    int ans = 0;
    for (int i = 0; i < M; ++i) {
        if (all_like & (1 << i)) ++ans;
    }
    cout << ans << endl;
    return 0;
}
