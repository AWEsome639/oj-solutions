#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<string> names(N);
    vector<long long> age(N);
    int mi = 0;
    for (int i = 0; i < N; ++i) {
        cin >> names[i] >> age[i];
        if (age[i] < age[mi]) mi = i;
    }
    for (int k = 0; k < N; ++k) cout << names[(mi + k) % N] << "\n";
    return 0;
}
