#include <bits/stdc++.h>
using namespace std;

// Memoization map for f(k) values
map<long long, long long> memo;

// Recursive function with memoization
long long f(long long k) {
    if (k == 0) return 1;
    auto it = memo.find(k);
    if (it != memo.end()) return it->second;
    long long res = f(k / 2) + f(k / 3);
    memo[k] = res;
    return res;
}

int main() {
    long long N;
    cin >> N;
    cout << f(N) << endl;
    return 0;
}
