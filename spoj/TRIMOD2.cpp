#include <cstdio>
typedef unsigned __int128 u128;
static u128 p3[45];
int main(){
    p3[0]=1; for(int i=1;i<45;i++) p3[i]=p3[i-1]*3;
    unsigned long long a;
    while(scanf("%llu",&a)==1){
        if(a==0){ printf("0\n"); continue; }
        int p1=0; while(p3[p1]<(u128)a) p1++;
        u128 f=0, m=1, n=0;
        for(int p=p1;p>=0;p--){
            if(f + m*(p3[p]-((u128)1<<p)) >= (u128)a) continue;
            f += m*p3[p];
            n += ((u128)1<<p);
            m*=2;
        }
        printf("%llu\n",(unsigned long long)n);
    }
    return 0;
}
