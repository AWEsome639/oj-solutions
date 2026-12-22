#include <bits/stdc++.h>
using namespace std;
int main() {
    set<int> s;
    for(int i=0,x;i<4;i++) {
        cin >> x;
        s.insert(x);
    }
    cout << 4 - s.size() << endl;
    return 0;
}