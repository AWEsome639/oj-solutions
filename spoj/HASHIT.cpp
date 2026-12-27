#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t;
    if(!(cin>>t)) return 0;
    string out;
    while(t--){
        int n; cin>>n;
        vector<string> tab(101);
        vector<char> used(101,0);
        for(int i=0;i<n;i++){
            string op; cin>>op;
            int colon=op.find(':');
            string kind=op.substr(0,colon), key=op.substr(colon+1);
            int h=0;
            for(int k=0;k<(int)key.size();k++) h += (int)(unsigned char)key[k]*(k+1);
            h = (19*h)%101;
            int pos[20];
            for(int j=0;j<20;j++) pos[j]=(h + j*j + 23*j)%101;
            if(kind=="ADD"){
                bool exists=false;
                for(int j=0;j<20;j++) if(used[pos[j]] && tab[pos[j]]==key){ exists=true; break; }
                if(exists) continue;
                for(int j=0;j<20;j++){
                    int p=pos[j];
                    if(!used[p]){ used[p]=1; tab[p]=key; break; }
                }
            } else if(kind=="DEL"){
                for(int j=0;j<20;j++){
                    int p=pos[j];
                    if(used[p] && tab[p]==key){ used[p]=0; tab[p].clear(); break; }
                }
            }
        }
        int cnt=0;
        for(int i=0;i<101;i++) if(used[i]) cnt++;
        out += to_string(cnt); out += '\n';
        for(int i=0;i<101;i++) if(used[i]){
            out += to_string(i); out += ':'; out += tab[i]; out += '\n';
        }
    }
    cout<<out;
    return 0;
}
