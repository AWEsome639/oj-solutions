#include <cstdio>
int main(){
    int a,b,c;
    if(scanf("%d %d %d",&a,&b,&c)!=3) return 0;
    for(int x=1;x<=127;x++) if(x%3==a && x%5==b && x%7==c) printf("%d\n",x);
    return 0;
}
