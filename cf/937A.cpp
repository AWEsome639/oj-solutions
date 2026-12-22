#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    set<int> s;
    for(int i=0,a;i<n;++i){
        cin >> a;
        if(a>0) s.insert(a);
    }
    cout << s.size() << endl;
    return 0;
}