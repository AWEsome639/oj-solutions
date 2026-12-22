#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    for(int i=1;i<=n;++i){
        for(int j=i;j>=1;--j){
            cout << j;
            if(j>1) cout << " ";
        }
        cout << "\n";
    }
    return 0;
}