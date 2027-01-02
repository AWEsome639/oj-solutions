#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(!(cin>>N)) return 0;
    vector<long long> a(N+1);
    for(int i=1;i<=N;++i) cin>>a[i];
    vector<pair<int,int>> ops;
    bool sorted=true;
    for(int i=1;i<N;++i) if(a[i]>a[i+1]){ sorted=false; break; }
    if(!sorted){
        int imx=1,imn=1;
        for(int i=2;i<=N;++i){
            if(a[i]>a[imx]) imx=i;
            if(a[i]<a[imn]) imn=i;
        }
        long long mx=a[imx], mn=a[imn];
        if(mn>=0){
            for(int i=1;i<N;++i) ops.push_back({i,i+1});
        } else if(mx<=0){
            for(int i=N;i>=2;--i) ops.push_back({i,i-1});
        } else if(mx >= -mn){
            for(int i=1;i<=N;++i) ops.push_back({imx,i});
            for(int i=1;i<N;++i) ops.push_back({i,i+1});
        } else {
            for(int i=1;i<=N;++i) ops.push_back({imn,i});
            for(int i=N;i>=2;--i) ops.push_back({i,i-1});
        }
    }
    cout << ops.size() << "\n";
    for(auto&p:ops) cout << p.first << " " << p.second << "\n";
    return 0;
}
