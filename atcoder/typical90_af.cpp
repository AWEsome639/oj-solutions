#include <bits/stdc++.h>
using namespace std;
int A[11][11];bool ng[11][11];
int main(){int N;if(scanf("%d",&N)!=1)return 0;
 for(int i=1;i<=N;i++)for(int j=1;j<=N;j++)scanf("%d",&A[i][j]);
 int M;scanf("%d",&M);
 for(int i=0;i<M;i++){int x,y;scanf("%d %d",&x,&y);ng[x][y]=ng[y][x]=true;}
 vector<int>p(N);for(int i=0;i<N;i++)p[i]=i+1;
 long long best=-1;
 do{bool ok=true;long long s=0;
   for(int j=0;j<N;j++){s+=A[p[j]][j+1];if(j+1<N&&ng[p[j]][p[j+1]]){ok=false;break;}}
   if(ok&&(best<0||s<best))best=s;
 }while(next_permutation(p.begin(),p.end()));
 printf("%lld\n",best);return 0;}
