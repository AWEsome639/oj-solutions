#include<bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while(t--) {
        long long m, n;
        cin >> m >> n;
        if(m > n)
            cout << m << " is greater than " << n << endl;
        else if(m < n)
            cout << m << " is smaller than " << n << endl;
        else
            cout << "n is equal m: " << n << endl;
    }
    return 0;
}