#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct P{ ll a,b; };
P add(P x,P y){return {x.a+y.a,x.b+y.b};}
P mul(P x,P y){ // (a+bw)(c+dw)
    return {x.a*y.a-x.b*y.b, x.a*y.b+x.b*y.a-x.b*y.b};
}
P omul(P x){ // w*(a+bw)
    return {-x.b, x.a-x.b};
}
P omul2(P x){ // w^2*(a+bw)
    return {x.b-x.a, -x.a};
}
int main(){
    int n,m; scanf("%d %d",&n,&m);
    int N=1; for(int i=0;i<m;i++) N*=3;
    vector<P> f(N,{0,0});
    for(int i=0;i<n;i++){
        char s[20]; scanf("%s",s);
        int idx=0,p=1;
        for(int j=0;j<m;j++){
            int d=s[j]-'1';
            idx+=d*p; p*=3;
        }
        f[idx]={1,0};
    }
    vector<int> p3(m+1); p3[0]=1;
    for(int i=1;i<=m;i++) p3[i]=p3[i-1]*3;
    for(int j=0;j<m;j++){
        int stride=p3[j], nxt=stride*3;
        for(int base=0;base<N;base+=nxt){
            for(int off=0;off<stride;off++){
                P a=f[base+off], b=f[base+off+stride], c=f[base+off+2*stride];
                P ap=add(add(a,b),c);
                P bp=add(add(a,omul(b)),omul2(c));
                P cp=add(add(a,omul2(b)),omul(c));
                f[base+off]=ap;
                f[base+off+stride]=bp;
                f[base+off+2*stride]=cp;
            }
        }
    }
    __int128 U=0,V=0;
    for(int i=0;i<N;i++){
        P h=f[i];
        P h2=mul(h,h);
        P h3=mul(h2,h);
        U+=h3.a; V+=h3.b;
    }
    // Sum over all characters of F[x]^3 = 3^m * (6*T + n), where T is the
    // wanted number of i<j<k triples (the n degenerate i=j=k triples must go).
    __int128 num=2*U-V-2*(__int128)n*(__int128)N;
    __int128 den=12*(__int128)N;
    ll ans=(ll)(num/den);
    printf("%lld\n",ans);
    return 0;
}
// Time: O(m 3^m), Memory: O(3^m)
