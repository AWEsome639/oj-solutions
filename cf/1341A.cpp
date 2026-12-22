#include<bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while(t--) {
        int n, a, b, c, d;
        cin >> n >> a >> b >> c >> d;
        int min_total = n * (a - b);
        int max_total = n * (a + b);
        int min_required = c - d;
        int max_required = c + d;
        if(max_total < min_required || min_total > max_required)
            cout << "No\n";
        else
            cout << "Yes\n";
    }
    return 0;
}