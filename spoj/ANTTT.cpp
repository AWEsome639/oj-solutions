#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
static int par[4005];
static int find(int x){while(par[x]!=x){par[x]=par[par[x]];x=par[x];}return x;}
static void uni(int a,int b){int ra=find(a),rb=find(b);if(ra!=rb)par[ra]=rb;}
static ll crs(ll ax,ll ay,ll bx,ll by,ll px,ll py){
    return (bx-ax)*(py-ay)-(by-ay)*(px-ax);
}
static bool onseg(ll ax,ll ay,ll bx,ll by,ll px,ll py){
    return min(ax,bx)<=px&&px<=max(ax,bx)&&min(ay,by)<=py&&py<=max(ay,by);
}
static bool inter(ll ax,ll ay,ll bx,ll by,ll cx,ll cy,ll dx,ll dy){
    ll d1=crs(ax,ay,bx,by,cx,cy);
    ll d2=crs(ax,ay,bx,by,dx,dy);
    ll d3=crs(cx,cy,dx,dy,ax,ay);
    ll d4=crs(cx,cy,dx,dy,bx,by);
    if(((d1>0&&d2<0)||(d1<0&&d2>0))&&((d3>0&&d4<0)||(d3<0&&d4>0)))return true;
    if(d1==0&&onseg(ax,ay,bx,by,cx,cy))return true;
    if(d2==0&&onseg(ax,ay,bx,by,dx,dy))return true;
    if(d3==0&&onseg(cx,cy,dx,dy,ax,ay))return true;
    if(d4==0&&onseg(cx,cy,dx,dy,bx,by))return true;
    return false;
}
int main(){
    int t;if(scanf("%d",&t)!=1)return 0;
    vector<ll> X1,Y1,X2,Y2;
    vector<ll> mnx,mxx,mny,mxy;
    while(t--){
        int n,m;
        if(scanf("%d %d",&n,&m)!=2)break;
        X1.assign(n,0);Y1.assign(n,0);X2.assign(n,0);Y2.assign(n,0);
        mnx.assign(n,0);mxx.assign(n,0);mny.assign(n,0);mxy.assign(n,0);
        for(int i=0;i<n;i++){
            scanf("%lld %lld %lld %lld",&X1[i],&Y1[i],&X2[i],&Y2[i]);
            mnx[i]=min(X1[i],X2[i]);mxx[i]=max(X1[i],X2[i]);
            mny[i]=min(Y1[i],Y2[i]);mxy[i]=max(Y1[i],Y2[i]);
            par[i]=i;
        }
        for(int i=0;i<n;i++){
            for(int j=i+1;j<n;j++){
                if(find(i)==find(j))continue;
                if(mxx[i]<mnx[j]||mxx[j]<mnx[i])continue;
                if(mxy[i]<mny[j]||mxy[j]<mny[i])continue;
                if(inter(X1[i],Y1[i],X2[i],Y2[i],X1[j],Y1[j],X2[j],Y2[j]))uni(i,j);
            }
        }
        for(int q=0;q<m;q++){
            int x,y;scanf("%d %d",&x,&y);
            printf("%s\n",find(x-1)==find(y-1)?"YES":"NO");
        }
    }
    return 0;
}
