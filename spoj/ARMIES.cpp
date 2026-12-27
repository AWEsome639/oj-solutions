#include <bits/stdc++.h>
using namespace std;

// Compare two armies according to the problem statement
string compare_armies(vector<int>& a, vector<int>& b) {
    sort(a.rbegin(), a.rend()); // Sort in non-increasing order
    sort(b.rbegin(), b.rend());
    int n = a.size(), m = b.size();
    int lim = min(n, m);
    for (int i = 0; i < lim; ++i) {
        if (a[i] > b[i]) return "Bajtocja";
        if (a[i] < b[i]) return "Megabajtolandia";
    }
    if (n > m) return "Bajtocja";
    if (n < m) return "Megabajtolandia";
    return "Draw";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int D;
    cin >> D;
    while (D--) {
        int B;
        cin >> B;
        vector<int> baj(B);
        for (int i = 0; i < B; ++i) cin >> baj[i];
        int M;
        cin >> M;
        vector<int> mega(M);
        for (int i = 0; i < M; ++i) cin >> mega[i];
        cout << compare_armies(baj, mega) << '\n';
    }
    return 0;
}
