#include <bits/stdc++.h>
using namespace std;

// Function to count the number of times n is divisible by 2
int count_two(int n) {
    int cnt = 0;
    while (n % 2 == 0) {
        n /= 2;
        ++cnt;
    }
    return cnt;
}

int main() {
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];

    // For each a_i, count the number of times it can be divided by 2
    vector<int> twos(N);
    for (int i = 0; i < N; ++i) {
        twos[i] = count_two(a[i]);
    }

    // The maximum number of operations is the sum of twos[]
    // Because in each operation, at least one a_i must be divided by 2,
    // and after all twos are used up, no more operation is possible.
    int ans = accumulate(twos.begin(), twos.end(), 0);
    cout << ans << endl;
    return 0;
}
