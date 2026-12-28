#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N,M;
    while(cin>>N>>M){
        if(N==0) break;
        array<int,3> item; cin>>item[0]>>item[1]>>item[2];
        sort(item.begin(),item.end());
        map<array<int,3>,int> cnt;
        for(int i=0;i<M;i++){
            array<int,3> b; cin>>b[0]>>b[1]>>b[2]; sort(b.begin(),b.end());
            cnt[b]++;
        }
        long long best=LLONG_MAX;
        for(auto &kv:cnt){
            auto &b=kv.first;
            if(kv.second>=N && b[0]>=item[0] && b[1]>=item[1] && b[2]>=item[2]){
                long long vol=1LL*b[0]*b[1]*b[2];
                long long iv=1LL*item[0]*item[1]*item[2];
                best=min(best, vol-iv);
            }
        }
        if(best==LLONG_MAX) cout<<"impossible\n";
        else cout<<best<<"\n";
    }
    return 0;
}
