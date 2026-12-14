#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(){
    int n;
    ll X,Y,Z;
    if(scanf("%d %lld %lld %lld",&n,&X,&Y,&Z)!=4) return 0;
    // slope-trick DP: neg stack holds negative-slope segments, pos stack positive ones.
    // lt, rt are lazy tags added to every element of the corresponding stack.
    stack<ll> neg, pos;
    ll lt=0, rt=0, res=0;
    for(int i=0;i<n;i++){
        int a,b;
        if(scanf("%d %d",&a,&b)!=2) return 0;
        lt -= Z;
        rt += Z;
        if(a>b){
            // excess soil: move segments from neg to pos, clamped to [-Y, X]
            for(int k=0;k<a-b;k++){
                ll l = -Y;
                if(!neg.empty()){
                    l = max(l, neg.top()+lt);
                    neg.pop();
                }
                pos.emplace(l-rt);
                res -= l;
            }
        }else if(b>a){
            // deficit: move segments from pos to neg, clamped to [-Y, X]
            for(int k=0;k<b-a;k++){
                ll r = X;
                if(!pos.empty()){
                    r = min(r, pos.top()+rt);
                    pos.pop();
                }
                neg.emplace(r-lt);
                res += r;
            }
        }
    }
    printf("%lld\n",res);
    return 0;
}
