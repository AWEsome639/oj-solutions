#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> f(n+1);
    for(int i=1;i<=n;++i) cin >> f[i];
    for(int i=1;i<=n;++i) {
        int a = f[i];
        int b = f[a];
        int c = f[b];
        if(c==i && i!=a && a!=b && b!=i) {
            cout << "YES" << endl;
            return 0;
        }
    }
    cout << "NO" << endl;
    return 0;
}