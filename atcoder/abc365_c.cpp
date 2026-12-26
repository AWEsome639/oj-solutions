#include <bits/stdc++.h>
using namespace std;

// Function to check if total subsidy with limit x is <= M
bool check(const vector<long long>& A, long long x, long long M) {
    long long sum = 0;
    for (size_t i = 0; i < A.size(); ++i) {
        sum += min(x, A[i]);
        if (sum > M) return false; // Early exit if over budget
    }
    return true;
}

int main() {
    // Read input
    int N;
    long long M;
    cin >> N >> M;
    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    // Calculate total sum of A
    long long total = 0;
    for (int i = 0; i < N; ++i) {
        total += A[i];
    }

    // If total sum is <= M, answer is infinite
    if (total <= M) {
        cout << "infinite" << endl;
        return 0;
    }

    // Binary search for the maximum x
    long long left = 0, right = *max_element(A.begin(), A.end());
    long long ans = 0;
    while (left <= right) {
        long long mid = left + (right - left) / 2;
        if (check(A, mid, M)) {
            ans = mid;
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    cout << ans << endl;
    return 0;
}
