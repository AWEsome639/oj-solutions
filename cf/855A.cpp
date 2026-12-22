#include<bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    set<string> s;
    while(n--) {
        string name;
        cin >> name;
        if(s.count(name)) cout << "YES\n";
        else {
            cout << "NO\n";
            s.insert(name);
        }
    }
    return 0;
}