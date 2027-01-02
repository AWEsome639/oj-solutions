#include <bits/stdc++.h>
using namespace std;
int N,sz;
struct Node{int pre,suf,ans,len;char lc,rc;};
vector<Node> t;
Node mergeN(const Node&a,const Node&b){
 Node c;c.len=a.len+b.len;c.lc=a.lc;c.rc=b.rc;
 c.pre=a.pre;if(a.pre==a.len&&a.rc==b.lc)c.pre=a.len+b.pre;
 c.suf=b.suf;if(b.suf==b.len&&a.rc==b.lc)c.suf=b.len+a.suf;
 c.ans=max(a.ans,b.ans);if(a.rc==b.lc)c.ans=max(c.ans,a.suf+b.pre);
 return c;}
char S[500005];
void pull(int p){t[p]=mergeN(t[2*p],t[2*p+1]);}
int main(){int Q;scanf("%d %d %s",&N,&Q,S);
 sz=1;while(sz<N)sz<<=1;t.assign(2*sz,{0,0,0,0,'#','#'});
 for(int i=0;i<sz;i++){char c=(i<N)?S[i]:0;t[sz+i]={1,1,1,1,c,c};}
 for(int i=sz-1;i>=1;i--)pull(i);
 while(Q--){int ty;scanf("%d",&ty);
  if(ty==1){int i;char x[3];scanf("%d %s",&i,x);int p=sz+i-1;t[p]={1,1,1,1,x[0],x[0]};for(p>>=1;p;p>>=1)pull(p);}
  else{int l,r;scanf("%d %d",&l,&r);l=l-1+sz;r=r-1+sz+1;Node res;bool first=true;
   // simple segment query collecting nodes
   vector<Node> left,right;
   while(l<r){if(l&1)left.push_back(t[l++]);if(r&1)right.push_back(t[--r]);l>>=1;r>>=1;}
   for(auto&n:left){if(first){res=n;first=false;}else res=mergeN(res,n);}
   for(int i=right.size()-1;i>=0;i--){if(first){res=right[i];first=false;}else res=mergeN(res,right[i]);}
   printf("%d\n",res.ans);}
 }
 return 0;}
