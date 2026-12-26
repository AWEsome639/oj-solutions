#include <bits/stdc++.h>
using namespace std;

// ABC295 C: for each color, every two socks of that color make one pair;
// total pairs = sum over colors floor(count/2). Sort and count runs.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];
    sort(A.begin(), A.end());
    long long pairs = 0;
    for (int i = 0; i < N; ) {
        int j = i;
        while (j < N && A[j] == A[i]) ++j;
        pairs += (j - i) / 2;
        i = j;
    }
    cout << pairs << '\n';
    return 0;
}
