#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n;
    vector<int> a(n), all(201*2+10);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
        all[a[i]] = 1;
    }
    cin >> m;
    vector<int> b(m);
    for (int i = 0; i < m; ++i) {
        cin >> b[i];
        all[b[i]] = 1;
    }
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < m; ++j)
            if (!all[a[i] + b[j]]) {
                cout << a[i] << " " << b[j] << endl;
                return 0;
            }
    return 0;
}