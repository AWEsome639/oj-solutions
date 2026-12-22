#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, x;
    cin >> n >> x;
    set<int> s;
    for (int i = 0, a; i < n; ++i) {
        cin >> a;
        s.insert(a);
    }
    int ops = 0;
    for (int i = 0; i < x; ++i) {
        if (!s.count(i)) ops++;
    }
    if (s.count(x)) ops++;
    cout << ops << endl;
    return 0;
}