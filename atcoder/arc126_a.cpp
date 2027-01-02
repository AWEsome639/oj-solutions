#include <bits/stdc++.h>
using namespace std;
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    long long P[5][3]={{5,0,0},{3,0,1},{1,0,2},{0,2,1},{2,2,0}};
    int ord[5]={0,1,2,3,4};
    while(T--){
        long long n2,n3,n4; if(scanf("%lld %lld %lld",&n2,&n3,&n4)!=3) return 0;
        long long best=0;
        for(int i=0;i<5;i++) ord[i]=i;
        do{
            long long r2=n2,r3=n3,r4=n4,cur=0;
            for(int k=0;k<5;k++){
                long long *p=P[ord[k]];
                long long m=LLONG_MAX;
                if(p[0]) m=min(m,r2/p[0]);
                if(p[1]) m=min(m,r3/p[1]);
                if(p[2]) m=min(m,r4/p[2]);
                if(m==LLONG_MAX) m=0;
                cur+=m; r2-=m*p[0]; r3-=m*p[1]; r4-=m*p[2];
            }
            best=max(best,cur);
        }while(next_permutation(ord,ord+5));
        printf("%lld\n",best);
    }
    return 0;
}
