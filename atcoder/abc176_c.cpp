#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Fast IO
    ios::sync_with_stdio(false);
    cin.tie(0);

    // Read input
    int N;
    cin >> N;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // prev_max: the maximum total height (person + stool) so far
    long long prev_max = 0;
    long long total_stool = 0;

    for (int i = 0; i < N; ++i) {
        // The minimum total height for this person is prev_max
        // So, stool height = max(0, prev_max - A[i])
        long long stool = max(0LL, prev_max - A[i]);
        total_stool += stool;
        // Update prev_max for next person
        prev_max = max(prev_max, A[i] + stool);
    }

    cout << total_stool << '\n';
    return 0;
}
