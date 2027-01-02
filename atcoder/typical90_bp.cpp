#include <bits/stdc++.h>
using namespace std;
int N,Q;
vector<int> par;vector<long long> pot; // pot[v] = B_v - B_parent
int find(int x,long long&acc){ // returns root, acc = B_x - B_root
 if(par[x]==x){acc=0;return x;}
 long long a2; int r=find(par[x],a2);
 pot[x]+=a2; par[x]=r; acc=pot[x]; return r;
}
int main(){scanf("%d %d",&N,&Q);
 par.resize(N+1);pot.assign(N+1,0);for(int i=1;i<=N;i++)par[i]=i;
 for(int qi=0;qi<Q;qi++){int t,x,y;long long v;scanf("%d %d %d %lld",&t,&x,&y,&v);
  if(t==0){
    // B_x - B_y = s*v where s=(-1)^x
    long long s=(x%2==0)?1:-1;
    long long ax,ay;int rx=find(x,ax),ry=find(y,ay);
    long long rhs=s*v; // B_x = B_y + rhs
    if(rx==ry)continue;
    // attach ry under rx: B_y - B_x = -rhs ; pot[ry] = B_y - B_rx = (B_x - B_rx) - rhs
    par[ry]=rx; pot[ry]=ax-rhs;
  } else {
    long long ax,ay;int rx=find(x,ax),ry=find(y,ay);
    if(rx!=ry){printf("Ambiguous\n");continue;}
    // B_x = s*v ; B_y = B_x + (ay - ax)
    long long s=(x%2==0)?1:-1;
    long long bx=s*v;
    long long by=bx+(ay-ax);
    long long sy=(y%2==0)?1:-1;
    printf("%lld\n",by/sy);
  }
 }
 return 0;}
