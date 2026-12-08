#include <cstdio>
int main(){
    int L,R; if(scanf("%d%d",&L,&R)!=2) return 0;
    long long ans=0;
    for(int i=L;i<=R;i++){
        int x=i;
        while(x){ if(x%10==2) ans++; x/=10; }
    }
    printf("%lld\n",ans);
    return 0;
}
