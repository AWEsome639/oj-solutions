#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int a, b, n;
    cin >> a >> b >> n;

    vector<vector<long long>> mat(a, vector<long long>(b));
    for (int i = 0; i < a; ++i) {
        for (int j = 0; j < b; ++j) {
            cin >> mat[i][j];
        }
    }

    // rmax[i][j] = max of mat[i][j..j+n-1]
    // rmin[i][j] = min of mat[i][j..j+n-1]
    vector<vector<long long>> rmax(a, vector<long long>(b - n + 1));
    vector<vector<long long>> rmin(a, vector<long long>(b - n + 1));

    for (int i = 0; i < a; ++i) {
        deque<int> dq_max, dq_min;
        for (int j = 0; j < b; ++j) {
            // maintain max deque
            while (!dq_max.empty() && mat[i][dq_max.back()] <= mat[i][j]) {
                dq_max.pop_back();
            }
            dq_max.push_back(j);
            if (dq_max.front() <= j - n) {
                dq_max.pop_front();
            }

            // maintain min deque
            while (!dq_min.empty() && mat[i][dq_min.back()] >= mat[i][j]) {
                dq_min.pop_back();
            }
            dq_min.push_back(j);
            if (dq_min.front() <= j - n) {
                dq_min.pop_front();
            }

            if (j >= n - 1) {
                rmax[i][j - n + 1] = mat[i][dq_max.front()];
                rmin[i][j - n + 1] = mat[i][dq_min.front()];
            }
        }
    }

    int cols = b - n + 1;
    long long ans = LLONG_MAX;

    // For each column in the compressed arrays, slide over rows
    for (int j = 0; j < cols; ++j) {
        deque<int> dq_max, dq_min;
        for (int i = 0; i < a; ++i) {
            // max deque
            while (!dq_max.empty() && rmax[dq_max.back()][j] <= rmax[i][j]) {
                dq_max.pop_back();
            }
            dq_max.push_back(i);
            if (dq_max.front() <= i - n) {
                dq_max.pop_front();
            }

            // min deque
            while (!dq_min.empty() && rmin[dq_min.back()][j] >= rmin[i][j]) {
                dq_min.pop_back();
            }
            dq_min.push_back(i);
            if (dq_min.front() <= i - n) {
                dq_min.pop_front();
            }

            if (i >= n - 1) {
                long long cur_max = rmax[dq_max.front()][j];
                long long cur_min = rmin[dq_min.front()][j];
                ans = min(ans, cur_max - cur_min);
            }
        }
    }

    cout << ans << "\n";
    return 0;
}
