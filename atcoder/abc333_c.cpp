#include <bits/stdc++.h>
using namespace std;

// ABC333 C: N-th smallest sum of exactly three repunits.
// A sum using repunit lengths <= L is determined uniquely by the multiset
// of the three lengths, so there are C(L+2,3) distinct sums. For L=12 that
// is C(14,3)=364 >= 333, and every sum using a repunit longer than 12 digits
// exceeds 3*R_12 = 333333333333, which is the largest sum in this set.
// Hence the 333rd smallest sum is always among these 364 sums.
int main() {
    int N;
    cin >> N;
    vector<long long> rep(13, 0);
    for (int i = 1; i <= 12; ++i) rep[i] = rep[i - 1] * 10 + 1;

    vector<long long> sums;
    for (int i = 1; i <= 12; ++i)
        for (int j = i; j <= 12; ++j)
            for (int k = j; k <= 12; ++k)
                sums.push_back(rep[i] + rep[j] + rep[k]);
    sort(sums.begin(), sums.end());
    sums.erase(unique(sums.begin(), sums.end()), sums.end());
    cout << sums[N - 1] << '\n';
    return 0;
}
