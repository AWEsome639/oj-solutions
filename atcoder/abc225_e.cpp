#include <bits/stdc++.h>
struct Iv{ long long al,ad,bl,bd; };
static bool lt(long long p1,long long q1,long long p2,long long q2){ /* p1/q1 < p2/q2 */
    return (__int128)p1*q2 < (__int128)p2*q1;
}
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<Iv> v(N);
    for(int i=0;i<N;i++){
        long long x,y; scanf("%lld %lld",&x,&y);
        // lower angle: (y-1)/x ; upper angle: y/(x-1)
        v[i].al = y-1; v[i].ad = x; v[i].bl = y; v[i].bd = x-1;
    }
    std::sort(v.begin(),v.end(),[](const Iv&a,const Iv&b){
        if(lt(a.bl,a.bd,b.bl,b.bd)) return true;
        if(lt(b.bl,b.bd,a.bl,a.bd)) return false;
        return lt(a.al,a.ad,b.al,b.ad);
    });
    long long ans=0, pl=0, pd=1; /* last upper bound, starts at 0/1 */
    for(int i=0;i<N;i++){
        /* lower >= last upper ? */
        if(!lt(v[i].al,v[i].ad,pl,pd)){
            ans++; pl=v[i].bl; pd=v[i].bd;
        }
    }
    printf("%lld\n",ans);
    return 0;
}
