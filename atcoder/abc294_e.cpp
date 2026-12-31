#include <cstdio>
#include <vector>
int main(){
    long long L; int n1,n2;
    if(scanf("%lld %d %d",&L,&n1,&n2)!=3) return 0;
    std::vector<long long> v1(n1), l1(n1), v2(n2), l2(n2);
    for(int i=0;i<n1;i++) scanf("%lld %lld",&v1[i],&l1[i]);
    for(int i=0;i<n2;i++) scanf("%lld %lld",&v2[i],&l2[i]);
    int i=0,j=0; long long ri=l1[0], rj=l2[0], ans=0;
    while(i<n1 && j<n2){
        long long m = ri<rj? ri:rj;
        if(v1[i]==v2[j]) ans += m;
        ri -= m; rj -= m;
        if(ri==0){ i++; if(i<n1) ri=l1[i]; }
        if(rj==0){ j++; if(j<n2) rj=l2[j]; }
    }
    printf("%lld\n",ans);
    return 0;
}
