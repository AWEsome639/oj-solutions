#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;

    vector<long long> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
    }

    deque<int> dq;
    int left = 0;
    int best = 0;

    for (int right = 0; right < n; ++right) {
        while (!dq.empty() && x[dq.back()] <= x[right]) {
            dq.pop_back();
        }
        dq.push_back(right);

        while (!dq.empty() && x[dq.front()] > y[right]) {
            if (dq.front() == left) {
                dq.pop_front();
            }
            ++left;

            while (!dq.empty() && dq.front() < left) {
                dq.pop_front();
            }
        }

        best = max(best, right - left + 1);
    }

    cout << best << '\n';
    return 0;
}
