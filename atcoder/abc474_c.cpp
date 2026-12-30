#include <cstdio>
#include <vector>
int main(){
    int n,q; if(scanf("%d %d",&n,&q)!=2) return 0;
    std::vector<int> P(n);
    for(int i=0;i<n;i++) if(scanf("%d",&P[i])!=1) return 0;
    std::vector<int> prv(n+1,0), nxt(n+1,0);
    for(int i=0;i<n;i++){
        int v=P[i];
        prv[v] = (i==0)? 0 : P[i-1];
        nxt[v] = (i==n-1)? 0 : P[i+1];
    }
    int head=P[0], tail=P[n-1];
    for(int i=0;i<q;i++){
        int a; if(scanf("%d",&a)!=1) return 0;
        if(head==a && tail==a) continue;
        int p=prv[a], nx=nxt[a];
        if(p) nxt[p]=nx; else head=nx;
        if(nx) prv[nx]=p; else tail=p;
        prv[a]=tail; nxt[tail]=a; nxt[a]=0; tail=a;
        if(head==0) head=a;
    }
    std::vector<int> out; int x=head;
    while(x){ out.push_back(x); x=nxt[x]; }
    for(size_t i=0;i<out.size();i++) printf("%d%s",out[i],(i+1==out.size())?"\n":" ");
    return 0;
}
