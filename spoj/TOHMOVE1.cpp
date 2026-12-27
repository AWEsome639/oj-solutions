#include <bits/stdc++.h>
using namespace std;

// Recursive helper: perform the k-th move of the optimal solution
// that moves n disks from rod 'from' to rod 'to' using 'via'.
void solve(int n, long long k, char from, char to, char via) {
    if (n == 0) return;                 // no disks, nothing to do
    long long half = (1LL << (n - 1)) - 1;  // number of moves in the first sub-tower
    if (k <= half) {
        // move is inside the first half: move n-1 disks from 'from' to 'via'
        solve(n - 1, k, from, via, to);
    } else if (k == half + 1) {
        // the middle move: the largest of these n disks goes from -> to
        cout << n << " : " << from << " => " << to << "\n";
    } else {
        // move is inside the second half: move n-1 disks from 'via' to 'to'
        solve(n - 1, k - half - 1, via, to, from);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int T;
    if (!(cin >> T)) return 0;
    while (T-- > 0) {
        long long N, a;
        cin >> N >> a;
        solve((int)N, a, 'A', 'C', 'B');
    }
    return 0;
}
