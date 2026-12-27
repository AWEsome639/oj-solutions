#include <bits/stdc++.h>
using namespace std;

// EASYMRKS - Easy Marks
// For each test case, compute the minimum x such that
// floor((sum + x) / (N + 1)) == K
// x = K * (N + 1) - sum

int main() {
    int T;
    cin >> T;
    for (int case_num = 1; case_num <= T; ++case_num) {
        int N, K;
        cin >> N >> K;
        int sum = 0;
        for (int i = 0; i < N; ++i) {
            int a;
            cin >> a;
            sum += a;
        }
        int x = K * (N + 1) - sum;
        cout << "Case " << case_num << ": " << x << endl;
    }
    return 0;
}
