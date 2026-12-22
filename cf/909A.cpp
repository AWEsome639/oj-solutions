#include <bits/stdc++.h>
using namespace std;
int main() {
    string a, b;
    cin >> a >> b;
    string res = a[0] + b.substr(0,1);
    for (int i = 1; i < a.size(); ++i) {
        string cur = a.substr(0, i+1) + b[0];
        if (cur < res) res = cur;
    }
    for (int j = 1; j < b.size(); ++j) {
        string cur = a[0] + b.substr(0, j+1);
        if (cur < res) res = cur;
    }
    for (int i = 1; i < a.size(); ++i)
        for (int j = 1; j < b.size(); ++j) {
            string cur = a.substr(0,i+1) + b.substr(0,j+1);
            if (cur < res) res = cur;
        }
    cout << res << endl;
}