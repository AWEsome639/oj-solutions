#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> h(n);
    for (int i = 0; i < n; ++i) cin >> h[i];
    int max_h = -1, max_id = -1;
    int min_h = 101, min_id = -1;
    for (int i = 0; i < n; ++i) {
        if (h[i] > max_h) {
            max_h = h[i];
            max_id = i;
        }
    }
    for (int i = n - 1; i >= 0; --i) {
        if (h[i] < min_h) {
            min_h = h[i];
            min_id = i;
        }
    }
    int res = max_id + (n - 1 - min_id);
    if (max_id > min_id) --res;
    cout << res << endl;
    return 0;
}