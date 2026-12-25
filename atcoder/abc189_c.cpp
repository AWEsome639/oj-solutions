#include <bits/stdc++.h>
using namespace std;

// Find the maximum number of oranges Takahashi can eat
// by choosing (l, r, x) as described in the problem.

int main() {
    int N;
    cin >> N;
    vector<int> A(N);
    for(int i=0; i<N; ++i) cin >> A[i];

    // Stack for indices, for finding previous and next less element
    vector<int> left(N), right(N);
    stack<int> st;

    // Find for each i, the leftmost index where A[j] < A[i] (j < i)
    for(int i=0; i<N; ++i) {
        while(!st.empty() && A[st.top()] >= A[i]) st.pop();
        if(st.empty()) left[i] = 0;
        else left[i] = st.top() + 1;
        st.push(i);
    }

    // Clear stack for next less element
    while(!st.empty()) st.pop();

    // Find for each i, the rightmost index where A[j] < A[i] (j > i)
    for(int i=N-1; i>=0; --i) {
        while(!st.empty() && A[st.top()] >= A[i]) st.pop();
        if(st.empty()) right[i] = N-1;
        else right[i] = st.top() - 1;
        st.push(i);
    }

    // For each i, the interval [left[i], right[i]] has A[i] as the minimum
    // So the best (l, r, x) for this i is (left[i]+1, right[i]+1, A[i])
    // The number of oranges is (right[i] - left[i] + 1) * A[i]
    long long ans = 0;
    for(int i=0; i<N; ++i) {
        long long cnt = 1LL * (right[i] - left[i] + 1) * A[i];
        if(cnt > ans) ans = cnt;
    }
    cout << ans << endl;
    return 0;
}
