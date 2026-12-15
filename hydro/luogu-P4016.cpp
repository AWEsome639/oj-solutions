#include <bits/stdc++.h>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;

    std::vector<long long> a(n);
    long long sum = 0;
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        sum += a[i];
    }

    long long avg = sum / n;  // the statement guarantees sum is divisible by n

    // pref[k] = sum of (a[i] - avg) for i < k.
    // If the edge between warehouse k-1 and warehouse k is cut open, pref[k]
    // is exactly the amount that has to be moved across that edge.
    std::vector<long long> pref(n, 0);
    for (int i = 1; i < n; ++i) {
        pref[i] = pref[i - 1] + a[i - 1] - avg;
    }

    // On a ring the flow over the closing edge (n-1, 0) is a free constant x,
    // so every edge flow equals pref[i] - x and the total moved amount is
    // sum |pref[i] - x|. That sum of absolute deviations is minimized when x
    // is the median of pref.
    std::sort(pref.begin(), pref.end());
    long long median = pref[n / 2];

    long long answer = 0;
    for (int i = 0; i < n; ++i) {
        long long d = pref[i] - median;
        answer += (d < 0 ? -d : d);
    }

    std::cout << answer << '\n';
    return 0;
}
