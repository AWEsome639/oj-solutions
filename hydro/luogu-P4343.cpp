#include <bits/stdc++.h>
using namespace std;

long long count_questions(long long n, const vector<long long>& a) {
    long long cur = 0;
    long long cnt = 0;
    for (long long v : a) {
        cur += v;
        if (cur < 0) cur = 0;
        if (cur >= n) {
            ++cnt;
            cur = 0;
        }
    }
    return cnt;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int l;
    long long k;
    cin >> l >> k;

    vector<long long> a(l);
    long long sum_positive = 0;

    for (int i = 0; i < l; ++i) {
        cin >> a[i];
        if (a[i] > 0) sum_positive += a[i];
    }

    long long low = 1;
    long long high = sum_positive + 1;

    // Find the smallest n with count(n) <= k.
    long long left = -1;
    long long lo = low, hi = high;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_questions(mid, a) <= k) {
            left = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }

    if (left == -1 || count_questions(left, a) != k) {
        cout << -1 << '\n';
        return 0;
    }

    // Find the largest n with count(n) >= k.
    long long right = -1;
    lo = low;
    hi = high;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        if (count_questions(mid, a) >= k) {
            right = mid;
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }

    cout << left << ' ' << right << '\n';
    return 0;
}
