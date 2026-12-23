#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    set<pair<int, int> > s; // pair (priority, client id), sorted ascending
    int op;
    while(cin >> op){
        if(op == 0){ // stop serving
            break;
        } else if(op == 1){
            int k, p;
            cin >> k >> p;
            s.insert(make_pair(p, k));
        } else if(op == 2){
            // serve the client with the highest priority
            if(s.empty()){
                cout << 0 << "\n";
            } else {
                set<pair<int, int> >::iterator it = s.end();
                --it;
                cout << it->second << "\n";
                s.erase(it);
            }
        } else if(op == 3){
            // serve the client with the lowest priority
            if(s.empty()){
                cout << 0 << "\n";
            } else {
                set<pair<int, int> >::iterator it = s.begin();
                cout << it->second << "\n";
                s.erase(it);
            }
        }
    }
    return 0;
}
