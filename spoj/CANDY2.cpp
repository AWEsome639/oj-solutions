#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    vector<array<ll,3>> a(N);
    for(int i=0;i<N;i++) scanf("%lld %lld %lld",&a[i][0],&a[i][1],&a[i][2]);
    vector<pair<ll,int>> cand[3];
    for(int f=0;f<3;f++){
        for(int i=0;i<N;i++) cand[f].push_back({a[i][f],i});
        sort(cand[f].rbegin(),cand[f].rend());
        if((int)cand[f].size()>3) cand[f].resize(3);
    }
    ll best=-1; int bi=0,bj=0,bk=0;
    for(auto &x: cand[0]) for(auto &y: cand[1]) for(auto &z: cand[2]){
        int i=x.second,j=y.second,k=z.second;
        if(i==j||i==k||j==k) continue;
        ll val=x.first+y.first+z.first;
        if(val>best){ best=val; bi=i; bj=j; bk=k; }
    }
    printf("%d\n%d\n%d\n",bi,bj,bk);
    return 0;
}
