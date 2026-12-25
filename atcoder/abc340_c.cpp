#include <bits/stdc++.h>
using namespace std;

// ABC340 C: cost(x) = 0 for x<2, otherwise x + cost(floor(x/2)) + cost(ceil(x/2)).
// Without memoization the same subproblems are expanded exponentially often.
// At each depth the arguments are at most two adjacent integers, so memoization
// leaves only O(log N) distinct states.
unordered_map<long long, long long> memo;

long long solve(long long x) {
    if (x < 2) return 0;
    auto it = memo.find(x);
    if (it != memo.end()) return it->second;
    long long res = x + solve(x / 2) + solve((x + 1) / 2);
    memo[x] = res;
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    cin >> N;
    cout << solve(N) << '\n';
    return 0;
}
