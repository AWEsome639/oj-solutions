#include <bits/stdc++.h>
using namespace std;
int main() {
    int T, x;
    cin >> T;
    while(T--) {
        cin >> x;
        if(x % 35 == 0) cout << "fizzbuzz\n";
        else if(x % 5 == 0) cout << "fizz\n";
        else if(x % 7 == 0) cout << "buzz\n";
        else cout << x << '\n';
    }
    return 0;
}