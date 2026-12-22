#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, x, hard = 0;
    cin >> n;
    for(int i = 0; i < n; ++i) {
        cin >> x;
        if(x == 1) hard = 1;
    }
    cout << (hard ? "HARD" : "EASY") << endl;
    return 0;
}