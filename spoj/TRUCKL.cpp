#include <bits/stdc++.h>
using namespace std;

// Memoization map for each test case
unordered_map<long long, long long> memo;

// Recursive function to compute number of piles
long long f(long long x, long long loadSize) {
    if (x <= loadSize) return 1;
    auto it = memo.find(x);
    if (it != memo.end()) return it->second;
    long long left = x / 2;
    long long right = x - left;
    long long res = f(left, loadSize) + f(right, loadSize);
    memo[x] = res;
    return res;
}

int main() {
    long long numCrates, loadSize;
    // Read until EOF
    while (cin >> numCrates >> loadSize) {
        memo.clear();
        cout << f(numCrates, loadSize) << endl;
    }
    return 0;
}
