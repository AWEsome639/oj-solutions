#include <bits/stdc++.h>
using namespace std;
map<int,pair<int,long long>> seg; // start -> (end, color)
long long cntc[500005];
int main(){
    int N,Q; scanf("%d %d",&N,&Q);
    for(int i=1;i<=N;i++){ seg[i]={i,i}; cntc[i]=1; }
    for(int q=0;q<Q;q++){
        int t; scanf("%d",&t);
        if(t==1){
            int x; long long c; scanf("%d %lld",&x,&c);
            auto it=seg.upper_bound(x); --it;
            int L=it->first, R=it->second.first; long long oc=it->second.second;
            if(oc==c) continue;
            seg.erase(it);
            cntc[oc]-=(R-L+1);
            cntc[c]+=(R-L+1);
            int nl=L, nr=R;
            auto rt=seg.upper_bound(R);
            if(rt!=seg.end() && rt->second.second==c){ nr=rt->second.first; seg.erase(rt); }
            if(nl>1){
                auto lt=seg.find(nl-1);
                if(lt==seg.end()){ auto tmp=seg.upper_bound(nl-1); if(tmp!=seg.begin()){--tmp; lt=tmp;} }
                if(lt!=seg.end() && lt->second.second==c){ nl=lt->first; seg.erase(lt); }
            }
            seg[nl]={nr,c};
        } else {
            long long c; scanf("%lld",&c);
            printf("%lld\n",cntc[c]);
        }
    }
    return 0;
}
