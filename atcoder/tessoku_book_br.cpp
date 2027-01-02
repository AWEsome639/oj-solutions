#include <bits/stdc++.h>
int main(){int N,M;if(scanf("%d %d",&N,&M)!=2)return 0;
int A[12];for(int i=0;i<N;i++)scanf("%d",&A[i]);
int masks[105];for(int i=0;i<M;i++){int x,y,z;scanf("%d %d %d",&x,&y,&z);masks[i]=(1<<(x-1))|(1<<(y-1))|(1<<(z-1));}
int start=0;for(int i=0;i<N;i++)if(A[i])start|=1<<i;
int goal=(1<<N)-1;std::vector<int> dist(1<<N,-1);std::queue<int> q;dist[start]=0;q.push(start);
while(!q.empty()){int s=q.front();q.pop();if(s==goal)break;
 for(int i=0;i<M;i++){int t=s^masks[i];if(dist[t]<0){dist[t]=dist[s]+1;q.push(t);}}}
printf("%d\n",dist[goal]);return 0;}
