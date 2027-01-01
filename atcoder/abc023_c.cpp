#include <bits/stdc++.h>
using namespace std;
int main(){
    long long R,C,K; if(!(cin>>R>>C>>K)) return 0;
    int N; cin>>N;
    vector<long long> row(R,0), col(C,0);
    vector<pair<int,int>> cs(N);
    for(int i=0;i<N;i++){int r,c;cin>>r>>c;--r;--c;cs[i]={r,c};row[r]++;col[c]++;}
    map<long long,long long> cRow, cCol;
    for(long long v:row) cRow[v]++;
    for(long long v:col) cCol[v]++;
    long long ans=0;
    for(auto &a:cRow){
        long long need=K-a.first;
        auto it=cCol.find(need);
        if(it!=cCol.end()) ans+=a.second*it->second;
    }
    for(auto &p:cs){
        long long s=row[p.first]+col[p.second];
        if(s==K) ans--;          // counted but actually K-1
        if(s==K+1) ans++;        // not counted but actually K
    }
    cout<<ans<<"\n";
    return 0;
}
