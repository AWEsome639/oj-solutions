#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    for(int i=1;i<=n;++i){
        for(int j=0;j<2*(n-i);++j) cout << ' ';
        for(int j=0;j<2*i-1;++j){
            cout << "*";
            if(j != 2*i-2) cout << " ";
        }
        cout << '\n';
    }
    return 0;
}