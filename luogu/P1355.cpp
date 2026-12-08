#include <cstdio>
typedef long long ll;
struct P{ ll x,y; };
ll cross(P a,P b,P c){ // (b-a) x (c-a)
    return (ll)(b.x-a.x)*(c.y-a.y) - (ll)(b.y-a.y)*(c.x-a.x);
}
int main(){
    P p[4];
    for(int i=0;i<4;i++){
        long long x,y;
        if(scanf(" (%lld,%lld)",&x,&y)!=2) return 0;
        p[i]={x,y};
    }
    ll c1=cross(p[0],p[1],p[3]);
    ll c2=cross(p[1],p[2],p[3]);
    ll c3=cross(p[2],p[0],p[3]);
    bool zero = (c1==0)||(c2==0)||(c3==0);
    bool pos = (c1>0)&&(c2>0)&&(c3>0);
    bool neg = (c1<0)&&(c2<0)&&(c3<0);
    if(zero) printf("4\n");        // 在边上（含顶点）
    else if(pos||neg) printf("1\n"); // 内部
    else printf("2\n");              // 外部
    return 0;
}
