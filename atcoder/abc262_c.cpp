#include <bits/stdc++.h>
using namespace std;

// ABC262 C: count pairs i<j with min(a[i],a[j])=i and max(a[i],a[j])=j.
// The multiset {a[i],a[j]} must be exactly {i,j}. Two disjoint cases:
// 1) both positions are fixed points: a[i]=i, a[j]=j -> C(F,2);
// 2) mutual transposition: a[i]=j, a[j]=i with i<j -> count once from i.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> a(N + 1);
    for (int i = 1; i <= N; ++i) cin >> a[i];
    long long fixed = 0;
    for (int i = 1; i <= N; ++i) if (a[i] == i) ++fixed;
    long long mutual = 0;
    for (int i = 1; i <= N; ++i) {
        int j = a[i];
        if (j > i && j <= N && a[j] == i) ++mutual;
    }
    long long ans = fixed * (fixed - 1) / 2 + mutual;
    cout << ans << '\n';
    return 0;
}
