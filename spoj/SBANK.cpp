#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int t;
    if(!(cin>>t)) return 0;
    string out;
    for(int tc=0;tc<t;tc++){
        int n; cin>>n;
        vector<string> v; v.reserve(n);
        for(int i=0;i<n;i++){
            string a,b,c,d,e,f;
            cin>>a>>b>>c>>d>>e>>f;
            v.push_back(a+" "+b+" "+c+" "+d+" "+e+" "+f);
        }
        sort(v.begin(), v.end());
        if(tc>0) out += '\n';
        int i=0;
        while(i<n){
            int j=i+1;
            while(j<n && v[j]==v[i]) j++;
            out += v[i];
            out += ' ';
            out += to_string(j-i);
            out += '\n';
            i=j;
        }
    }
    cout << out;
    return 0;
}
