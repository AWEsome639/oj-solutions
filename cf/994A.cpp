#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m;
    cin >> n >> m;
    vector<int> a(n), b(m);
    for (int &x : a) cin >> x;
    set<int> s;
    for (int &x : b) {
        cin >> x;
        s.insert(x);
    }
    for (int x : a) {
        if (s.count(x)) cout << x << " ";
    }
    return 0;
}