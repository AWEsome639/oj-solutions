#include <bits/stdc++.h>
using namespace std;
int main(){
    long long N; int M; if(!(cin>>N>>M)) return 0;
    vector<pair<long long,long long>> ps(M);
    for(int i=0;i<M;i++) cin>>ps[i].first>>ps[i].second;
    sort(ps.begin(),ps.end());
    set<long long> cur; cur.insert(N);
    int i=0;
    while(i<M){
        int j=i; while(j<M && ps[j].first==ps[i].first) j++;
        vector<long long> del, add;
        for(int t=i;t<j;t++){
            long long y=ps[t].second;
            bool diag=false;
            if(cur.count(y-1)) diag=true;
            if(cur.count(y+1)) diag=true;
            if(cur.count(y)) del.push_back(y);
            if(diag) add.push_back(y);
        }
        for(long long y:del) cur.erase(y);
        for(long long y:add) cur.insert(y);
        i=j;
    }
    cout<<(long long)cur.size()<<"\n";
    return 0;
}
