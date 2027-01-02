#include <bits/stdc++.h>
using namespace std;
int main(){int N,X;if(scanf("%d %d",&N,&X)!=2)return 0;string A;cin>>A;X--;
vector<char>vis(N,0);queue<int>q;vis[X]=1;q.push(X);
while(!q.empty()){int p=q.front();q.pop();for(int d=-1;d<=1;d+=2){int np=p+d;if(np<0||np>=N)continue;if(vis[np])continue;if(A[np]=='#')continue;vis[np]=1;q.push(np);}}
for(int i=0;i<N;i++){if(A[i]=='#')putchar('#');else putchar(vis[i]?'@':'.');}putchar('\n');return 0;}
