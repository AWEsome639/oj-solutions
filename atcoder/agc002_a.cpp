#include <cstdio>
int main(){
    long long a,b; if(scanf("%lld %lld",&a,&b)!=2) return 0;
    if(a<=0 && b>=0){ printf("Zero\n"); return 0; }
    if(b<0){ long long c=b-a+1; printf("%s\n", (c%2)?"Negative":"Positive"); return 0; }
    printf("Positive\n");
    return 0;
}
