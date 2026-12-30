#include <cstdio>
#include <queue>
#include <vector>
int main(){long long a;int N;scanf("%lld %d",&a,&N);std::vector<int> dist(1000000,-1);std::queue<int> q;dist[1]=0;q.push(1);while(!q.empty()){int x=q.front();q.pop();if(x==N){printf("%d\n",dist[x]);return 0;}long long nx=(long long)x*a;if(nx<1000000&&dist[(int)nx]<0){dist[(int)nx]=dist[x]+1;q.push((int)nx);}int nd=0,t=x;while(t){nd++;t/=10;}if(nd>=2&&x%10!=0){int last=x%10;int y=x/10;int p=1;for(int i=0;i<nd-1;i++)p*=10;int ny=last*p+y;if(dist[ny]<0){dist[ny]=dist[x]+1;q.push(ny);}}}printf("-1\n");return 0;}
