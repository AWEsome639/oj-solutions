#include <cstdio>
int main(){
    int T; scanf("%d",&T);
    while(T--){
        long long X,Y,Z; scanf("%lld %lld %lld",&X,&Y,&Z);
        int ok = (X>=1) && (Z<=X) && (Y<=2*X) && (Z>=1 || Y%2==0);
        printf("%s\n", ok? "Yes":"No");
    }
    return 0;
}
