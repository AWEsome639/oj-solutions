#include <bits/stdc++.h>
using namespace std;

// Check if the three numbers can be arranged as 5, 7, 5
int main() {
    int a, b, c;
    cin >> a >> b >> c;
    vector<int> v = {a, b, c};
    sort(v.begin(), v.end());
    // After sorting, should be [5,5,7]
    if (v[0] == 5 && v[1] == 5 && v[2] == 7) {
        cout << "YES" << endl;
    } else {
        cout << "NO" << endl;
    }
    return 0;
}
