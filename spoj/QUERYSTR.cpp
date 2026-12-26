#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin>>T)) return 0;
    while(T--){
        string s; cin>>s;
        int n=s.size();
        string r(s.rbegin(), s.rend());
        vector<int> z(n,0);
        int l=0, rr=0;
        for(int i=1;i<n;i++){
            if(i<rr) z[i]=min(rr-i, z[i-l]);
            while(i+z[i]<n && r[z[i]]==r[i+z[i]]) z[i]++;
            if(i+z[i]>rr){ l=i; rr=i+z[i]; }
        }
        if(n>0) z[0]=n;
        int N; cin>>N;
        string out;
        out.reserve((size_t)N*3);
        for(int i=0;i<N;i++){
            int x; cin>>x;
            out += to_string(z[n-x]);
            out.push_back('\n');
        }
        cout<<out;
    }
    return 0;
}
