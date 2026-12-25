#include <bits/stdc++.h>
using namespace std;

// abc142_c Go to School: A_i = number of students in the classroom when
// student i entered (including student i).  Since students enter one by one
// and stay, the first entrant has A_i = 1, the second 2, ..., the last N.
// A_i are N distinct values in [1,N], hence a permutation.  The entry order is
// the student numbers ordered by increasing A_i.
// (gpt-4.1 draft had the direction reversed: it output A_i from N down to 1,
// which yields 2 1 3 instead of 3 1 2 on sample 1; rewritten here.)
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> atTime(N + 1, 0);
    for (int i = 1; i <= N; ++i) {
        int a;
        cin >> a;
        atTime[a] = i;
    }
    for (int t = 1; t <= N; ++t) {
        if (t > 1) cout << ' ';
        cout << atTime[t];
    }
    cout << '\n';
    return 0;
}
