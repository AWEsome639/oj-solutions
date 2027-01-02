#include <bits/stdc++.h>
using namespace std;
int f[200005];
int find(int x){while(f[x]!=x){f[x]=f[f[x]];x=f[x];}return x;}
bool uni(int a,int b){a=find(a);b=find(b);if(a==b)return false;f[a]=b;return true;}
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
vector<int>A(M+1),B(M+1);
for(int i=1;i<=M;i++)scanf("%d %d",&A[i],&B[i]);
int Q;scanf("%d",&Q);
vector<int>qt(Q),qx(Q),qy(Q);vector<char>removed(M+1,0);
for(int i=0;i<Q;i++){scanf("%d",&qt[i]);if(qt[i]==1){scanf("%d",&qx[i]);removed[qx[i]]=1;}else scanf("%d %d",&qx[i],&qy[i]);}
for(int i=1;i<=N;i++)f[i]=i;
for(int i=1;i<=M;i++)if(!removed[i])uni(A[i],B[i]);
vector<string>ans;
for(int i=Q-1;i>=0;i--){if(qt[i]==1)uni(A[qx[i]],B[qx[i]]);else ans.push_back(find(qx[i])==find(qy[i])?"Yes":"No");}
for(int i=(int)ans.size()-1;i>=0;i--)printf("%s\n",ans[i].c_str());
return 0;}
