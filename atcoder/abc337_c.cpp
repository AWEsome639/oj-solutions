#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    vector<int> A(N);
    for (int i = 0; i < N; ++i) cin >> A[i];

    // next_person[x] = y means person x is immediately followed by person y
    vector<int> next_person(N + 1, 0); // 1-based indexing
    int front = -1;
    for (int i = 0; i < N; ++i) {
        if (A[i] == -1) {
            front = i + 1; // person numbers are 1-based
        } else {
            next_person[A[i]] = i + 1;
        }
    }

    // Output the order from front to back
    vector<int> ans;
    int cur = front;
    while (cur != 0) {
        ans.push_back(cur);
        cur = next_person[cur];
    }
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
    return 0;
}
