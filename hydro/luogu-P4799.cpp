#include <bits/stdc++.h>
using namespace std;

/* meet in the middle:
   split the N matches into two halves, enumerate all subset sums
   of each half (at most 2^20 = 1048576 per half), then for every
   sum s of the first half count how many sums t of the second half
   satisfy s + t <= M (binary search on the sorted second half). */

int main() {
    int N;
    long long M;
    if (scanf("%d %lld", &N, &M) != 2) return 0;

    vector<long long> price(N);
    for (int i = 0; i < N; i++) scanf("%lld", &price[i]);

    int half = N / 2;

    /* all subset sums of price[0 .. half-1] that do not exceed M */
    vector<long long> left(1, 0LL);
    for (int i = 0; i < half; i++) {
        size_t cur = left.size();
        for (size_t j = 0; j < cur; j++) {
            long long s = left[j] + price[i];
            if (s <= M) left.push_back(s);
        }
    }

    /* all subset sums of price[half .. N-1] that do not exceed M */
    vector<long long> right(1, 0LL);
    for (int i = half; i < N; i++) {
        size_t cur = right.size();
        for (size_t j = 0; j < cur; j++) {
            long long s = right[j] + price[i];
            if (s <= M) right.push_back(s);
        }
    }

    sort(right.begin(), right.end());

    long long ans = 0;
    for (size_t i = 0; i < left.size(); i++) {
        long long remain = M - left[i];
        ans += (long long)(upper_bound(right.begin(), right.end(), remain) - right.begin());
    }

    printf("%lld\n", ans);
    return 0;
}
