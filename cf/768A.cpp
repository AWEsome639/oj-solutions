#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    int mi = *min_element(a.begin(), a.end());
    int ma = *max_element(a.begin(), a.end());
    int cnt = 0;
    for (int x : a) {
        if (x != mi && x != ma) ++cnt;
    }
    cout << cnt << endl;
    return 0;
}