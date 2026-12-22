#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    for(int i=1;i<=n;++i) {
        if(i%3!=0) {
            cout << i << '\n';
        } else {
            int x = i, c = 0;
            while(x%3==0) {
                ++c;
                x/=3;
            }
            for(int j=0;j<c;++j) {
                if(j) cout << '-';
                cout << "fizz";
            }
            cout << '\n';
        }
    }
    return 0;
}