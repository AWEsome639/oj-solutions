#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long A, B;
    if (!(cin >> N >> A >> B)) return 0;
    long long W = A + B;
    vector<long long> r(N);
    for (int i = 0; i < N; ++i) {
        long long d;
        cin >> d;
        r[i] = d % W;
    }
    sort(r.begin(), r.end());
    r.erase(unique(r.begin(), r.end()), r.end());
    int k = (int)r.size();
    if (k == 1) {
        cout << "Yes\n";
        return 0;
    }
    long long maxGap = 0;
    for (int i = 1; i < k; ++i) maxGap = max(maxGap, r[i] - r[i - 1]);
    maxGap = max(maxGap, r[0] + W - r[k - 1]);
    // All residues fit in A consecutive holiday days iff the complementary
    // empty circular gap is at least W - (A - 1) = W - A + 1 = B + 1.
    long long need = W - A + 1;
    cout << (maxGap >= need ? "Yes\n" : "No\n");
    return 0;
}
