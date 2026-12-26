#include <bits/stdc++.h>
using namespace std;

int main() {
    int W;
    cin >> W;
    vector<int> w;
    // group 1: 1..100
    for (int i = 1; i <= 100; i++) w.push_back(i);
    // group 2: 100,200,...,9900
    for (int i = 1; i <= 99; i++) w.push_back(i * 100);
    // group 3: 10000,20000,...,990000
    for (int i = 1; i <= 99; i++) w.push_back(i * 10000);

    cout << w.size() << "\n";
    for (int i = 0; i < (int)w.size(); i++) {
        if (i) cout << " ";
        cout << w[i];
    }
    cout << "\n";
    return 0;
}
