#include <cstdio>
#include <algorithm>
using namespace std;
const int N=1<<19;
int seg[2*N];
void upd(int p,int v){p+=N;seg[p]=v;for(p>>=1;p;p>>=1)seg[p]=max(seg[p<<1],seg[p<<1|1]);}
int qry(int l,int r){int res=0;for(l+=N,r+=N;l<=r;l>>=1,r>>=1){if(l&1)res=max(res,seg[l++]);if(!(r&1))res=max(res,seg[r--]);}return res;}
int main(){
    int M,D; if(scanf("%d%d",&M,&D)!=2) return 0;
    int len=0,t=0;
    while(M--){
        char op[2];int x;scanf("%s%d",op,&x);
        if(op[0]=='A'){int v=(x+t)%D;upd(++len,v);}
        else {t=qry(len-x+1,len);printf("%d\n",t);}
    }
    return 0;
}
