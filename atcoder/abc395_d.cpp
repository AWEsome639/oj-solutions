#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;scanf("%d %d",&N,&Q);vector<int> pbox(N+1),bnest(N+1),nbox(N+1);for(int i=1;i<=N;i++){pbox[i]=i;bnest[i]=i;nbox[i]=i;}while(Q--){int t;scanf("%d",&t);if(t==1){int a,b;scanf("%d %d",&a,&b);pbox[a]=nbox[b];}else if(t==2){int a,b;scanf("%d %d",&a,&b);int ba=nbox[a],bb=nbox[b];swap(nbox[a],nbox[b]);bnest[ba]=b;bnest[bb]=a;}else{int a;scanf("%d",&a);printf("%d\n",bnest[pbox[a]]);}}return 0;}
