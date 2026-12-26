#include <bits/stdc++.h>
using namespace std;

// ABC228 C: Student i can reach at best S_i + 300 (all other students get 0 on
// day 4, which only lowers their totals). So i can be in the top K iff fewer
// than K students currently have a total STRICTLY GREATER than S_i + 300.
// sorted is descending; lower_bound with greater<int> finds the first element
// that is <= best, so its index equals the count of elements > best.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    if (!(cin >> N >> K)) return 0;
    vector<int> S(N);
    for (int i = 0; i < N; ++i) {
        int a, b, c;
        cin >> a >> b >> c;
        S[i] = a + b + c;
    }
    vector<int> sorted = S;
    sort(sorted.begin(), sorted.end(), greater<int>());
    for (int i = 0; i < N; ++i) {
        int best = S[i] + 300;
        int cnt = (int)(lower_bound(sorted.begin(), sorted.end(), best, greater<int>()) - sorted.begin());
        cout << (cnt < K ? "Yes" : "No") << '\n';
    }
    return 0;
}
