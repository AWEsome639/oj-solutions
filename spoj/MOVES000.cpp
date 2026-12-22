#include <bits/stdc++.h>
using namespace std;
static const int MAXN=250000+5;
static int ls[MAXN],rs[MAXN],sz[MAXN];
static unsigned rnd[MAXN];
static char val[MAXN];
static int nodes=0;
static mt19937 rng(712367);
static inline void pull(int x){sz[x]=sz[ls[x]]+sz[rs[x]]+1;}
static int merge_t(int a,int b){if(!a)return b;if(!b)return a;if(rnd[a]>rnd[b]){rs[a]=merge_t(rs[a],b);pull(a);return a;}else{ls[b]=merge_t(a,ls[b]);pull(b);return b;}}
static void split_t(int t,int k,int &a,int &b){if(!t){a=b=0;return;}if(sz[ls[t]]>=k){split_t(ls[t],k,a,ls[t]);b=t;pull(b);}else{split_t(rs[t],k-sz[ls[t]]-1,rs[t],b);a=t;pull(a);}}
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;static char s[MAXN];if(scanf("%s",s)!=1)return 0;int root=0;for(int i=0;i<n;i++){++nodes;val[nodes]=s[i];ls[nodes]=rs[nodes]=0;sz[nodes]=1;rnd[nodes]=rng();root=merge_t(root,nodes);}while(m--){int L,R;scanf("%d %d",&L,&R);int a,bc,b,c;split_t(root,L-1,a,bc);split_t(bc,R-L+1,b,c);root=merge_t(b,merge_t(a,c));}
 static char out[MAXN];int top=0;static int st[MAXN],sp=0;int cur=root;while(cur||sp){while(cur){st[sp++]=cur;cur=ls[cur];}cur=st[--sp];out[top++]=val[cur];cur=rs[cur];}out[top]=0;puts(out);return 0;}
