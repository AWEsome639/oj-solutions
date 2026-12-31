#include <bits/stdc++.h>
int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    int sz=1; while(sz<n) sz<<=1;
    std::vector<long long> sum(2*sz,0), mn(2*sz,LLONG_MAX), a(n);
    for(int i=0;i<n;i++){ long long v; scanf("%lld",&v); a[i]=v; sum[sz+i]=v; mn[sz+i]=v; }
    for(int i=sz-1;i>=1;i--){ sum[i]=sum[2*i]+sum[2*i+1]; mn[i]=std::min(mn[2*i],mn[2*i+1]); }
    int p;
    if(scanf("%d",&p)!=1) return 0;
    char op[32];
    while(p--){
        long long x=0,y=0;
        scanf("%s %lld %lld",op,&x,&y);
        if(op[0]=='C'){
            int l=(int)x, r=(int)y;
            long long s=0, m=LLONG_MAX;
            int L=l+sz, R=r+sz+1;
            while(L<R){
                if(L&1){ s+=sum[L]; m=std::min(m,mn[L]); L++; }
                if(R&1){ R--; s+=sum[R]; m=std::min(m,mn[R]); }
                L>>=1; R>>=1;
            }
            printf("%lld\n", s-m);
        } else {
            int idx=(int)y;
            if(op[0]=='E') a[idx]-=x; else a[idx]+=x;
            int i=sz+idx; sum[i]=a[idx]; mn[i]=a[idx];
            for(i>>=1;i;i>>=1){ sum[i]=sum[2*i]+sum[2*i+1]; mn[i]=std::min(mn[2*i],mn[2*i+1]); }
        }
    }
    return 0;
}
