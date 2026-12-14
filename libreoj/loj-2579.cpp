#include <bits/stdc++.h>
using namespace std;

int N;
string S;
vector<int> R;

void manacher() {
    int Max = 0, Id = 0;
    for (int i = 1; i <= N; i++) {
        R[i] = (Max >= i) ? min(Max - i, R[2 * Id - i]) : 0;
        while (i - R[i] >= 1 && i + R[i] + 1 <= N &&
               S[i - R[i]] == S[i + R[i] + 1])
            R[i]++;
        if (R[i] + i > Max) { Max = R[i] + i; Id = i; }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> S;
    S = " " + S;
    R.assign(N + 2, 0);
    manacher();
    vector<int> Ord(N + 1);
    iota(Ord.begin() + 1, Ord.end(), 1);
    sort(Ord.begin() + 1, Ord.end(), [](int a, int b) {
        return a - R[a] < b - R[b];
    });
    set<int> D;
    int Last = 1, Ans = 0;
    for (int i = 1; i <= N; i++) {
        while (Last <= N && Ord[Last] - R[Ord[Last]] <= i)
            D.insert(Ord[Last++]);
        set<int>::iterator it = D.upper_bound(i + R[i] / 2);
        if (it == D.begin()) continue;
        --it;
        Ans = max(Ans, *it - i);
    }
    cout << Ans * 4 << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
