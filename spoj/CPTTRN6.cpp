#include <bits/stdc++.h>
using namespace std;

int main() {
    int t; cin >> t;
    for(int test=0; test<t; ++test) {
        int l, c, h, w;
        cin >> l >> c >> h >> w;

        // Prepare separator and content lines
        string sep = "";
        for(int i=0; i<c; ++i) {
            sep += string(w, '-') + "+";
        }
        sep += string(w, '-');

        string content = "";
        for(int i=0; i<c; ++i) {
            content += string(w, '.') + "|";
        }
        content += string(w, '.');

        for(int row=0; row<=l; ++row) {
            // Print h content lines
            for(int i=0; i<h; ++i) {
                cout << content << '\n';
            }
            // Print separator line except after last block (don't print after last row if row==l)
            if(row < l) 
                cout << sep << '\n';
        }
        if(test != t-1) cout << '\n';
    }
    return 0;
}