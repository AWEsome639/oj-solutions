#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    for(int test=0; test<t; ++test) {
        int l, c, s;
        cin >> l >> c >> s;
        int line_len = 1 + c*(s+1);

        auto print_sep = [&]() {
            for(int i=0; i<line_len; ++i) cout << '*';
            cout << '\n';
        };

        if(test) cout << '\n';

        for(int i=0; i<l; ++i) {
            print_sep();
            for(int k=0; k<s; ++k) {
                cout << '*';
                for(int j=0; j<c; ++j) {
                    if((i+j)%2==0) {
                        for(int x=0; x<k; ++x) cout << '.';
                        cout << '\\';
                        for(int x=0; x<s-1-k; ++x) cout << '.';
                    } else {
                        for(int x=0; x<s-1-k; ++x) cout << '.';
                        cout << '/';
                        for(int x=0; x<k; ++x) cout << '.';
                    }
                    cout << '*';
                }
                cout << '\n';
            }
        }
        print_sep();
    }
    return 0;
}