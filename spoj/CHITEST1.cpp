#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    for(int i = 0; i < N; ++i) {
        long double a, b;
        cin >> a >> b;
        long double s = a + b;
        stringstream ss;
        ss << fixed << setprecision(10) << s;
        string res = ss.str();
        // Strip trailing zeros
        while(res.back() == '0') res.pop_back();
        // If ends with dot, remove
        if(res.back() == '.') res.pop_back();
        cout << res << '\n';
    }
    return 0;
}