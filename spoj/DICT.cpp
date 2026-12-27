#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int N;
    if(!(cin>>N)) return 0;
    vector<string> dict(N);
    for(int i=0;i<N;i++) cin>>dict[i];
    sort(dict.begin(), dict.end());
    dict.erase(unique(dict.begin(), dict.end()), dict.end());
    int K; cin>>K;
    string out;
    out.reserve((size_t)K*24);
    for(int i=1;i<=K;i++){
        string q; cin>>q;
        out += "Case #" + to_string(i) + ":\n";
        auto it = lower_bound(dict.begin(), dict.end(), q);
        bool any=false;
        while(it!=dict.end() && it->size()>=q.size() && it->compare(0,q.size(),q)==0){
            if(it->size()>q.size()){
                out += *it;
                out += '\n';
                any=true;
            }
            ++it;
        }
        if(!any) out += "No match.\n";
    }
    cout << out;
    return 0;
}
