#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    for(int i=0;i<n;++i){
        for(int s=0;s<2*i;++s) cout << ' ';
        int stars = 2*(n-i)-1;
        for(int j=0;j<stars;++j){
            cout << "*";
            if(j!=stars-1) cout << " ";
        }
        cout << "\n";
    }
    return 0;
}