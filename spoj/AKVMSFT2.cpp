#include <bits/stdc++.h>
using namespace std;

// ASCII only comments

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        vector<int> A(N);
        long long sum = 0;
        for (int i = 0; i < N; ++i) {
            cin >> A[i];
            sum += A[i];
        }
        if (sum % N != 0) {
            cout << -1 << '\n';
            continue;
        }
        int target = sum / N;
        // Use multiset to simulate value multiset
        multiset<int> ms(A.begin(), A.end());
        int steps = 0;
        const int MAX_STEPS = 10000000;
        while (true) {
            int mn = *ms.begin();
            int mx = *ms.rbegin();
            if (mn == mx) {
                cout << steps << '\n';
                break;
            }
            int diff = mx - mn;
            int move = (diff + 1) / 2; // ceil((mx-mn)/2)
            // Remove one mx and one mn
            ms.erase(ms.find(mx));
            ms.erase(ms.find(mn));
            ms.insert(mx - move);
            ms.insert(mn + move);
            ++steps;
            if (steps > MAX_STEPS) {
                cout << -1 << '\n';
                break;
            }
        }
    }
    return 0;
}
