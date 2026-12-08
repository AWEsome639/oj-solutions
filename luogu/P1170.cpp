#include <cstdio>
#include <cstdlib>
int gcd(int a,int b){return b?gcd(b,a%b):a;}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int x1,y1,x2,y2;scanf("%d%d%d%d",&x1,&y1,&x2,&y2);
        int dx=abs(x1-x2),dy=abs(y1-y2);
        puts(gcd(dx,dy)>1?"yes":"no");
    }
    return 0;
}
