#include <bits/stdc++.h>
using namespace std;

int R, S;
vector<vector<long long>> A;
vector<vector<int>> good;

int main() {
    scanf("%d %d", &R, &S);
    A.assign(R, vector<long long>(S));
    for (int i = 0; i < R; i++)
        for (int j = 0; j < S; j++)
            scanf("%lld", &A[i][j]);

    int r = R - 1, c = S - 1;
    good.assign(r, vector<int>(c, 0));
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (A[i][j] + A[i+1][j+1] <= A[i][j+1] + A[i+1][j])
                good[i][j] = 1;
        }
    }

    long long ans = 0;
    vector<int> h(c, 0);
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++)
            h[j] = good[i][j] ? h[j] + 1 : 0;

        vector<int> left(c, -1), right(c, c);
        stack<int> st;
        for (int j = 0; j < c; j++) {
            while (!st.empty() && h[st.top()] >= h[j]) st.pop();
            left[j] = st.empty() ? -1 : st.top();
            st.push(j);
        }
        while (!st.empty()) st.pop();
        for (int j = c - 1; j >= 0; j--) {
            while (!st.empty() && h[st.top()] >= h[j]) st.pop();
            right[j] = st.empty() ? c : st.top();
            st.push(j);
        }
        for (int j = 0; j < c; j++) {
            if (h[j] == 0) continue;
            int w = right[j] - left[j] - 1;
            long long area = (long long)(h[j] + 1) * (w + 1);
            ans = max(ans, area);
        }
    }

    // A valid super-cool submatrix needs at least 2 rows and 2 cols.
    if (R >= 2 && S >= 2) printf("%lld\n", ans);
    else printf("0\n");
    return 0;
}
// Time: O(R*S), Memory: O(R*S)
