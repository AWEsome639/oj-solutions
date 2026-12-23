#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<long long> A(N);
        for (int i = 0; i < N; ++i) {
            cin >> A[i];
        }
        long long P;
        cin >> P;

        // Sort the array for two-pointer approach
        sort(A.begin(), A.end());

        bool found = false;
        // Fix the first element
        for (int i = 0; i < N - 2 && !found; ++i) {
            int left = i + 1;
            int right = N - 1;
            while (left < right) {
                long long sum = A[i] + A[left] + A[right];
                if (sum == P) {
                    found = true;
                    break;
                } else if (sum < P) {
                    ++left;
                } else {
                    --right;
                }
            }
        }
        cout << (found ? "YES" : "NO") << '\n';
    }
    return 0;
}
