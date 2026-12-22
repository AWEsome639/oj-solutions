#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int N; ll D[20]; int bestv=0;
void dfs(int i,ll x,int c){
 if(c+(N-i)<=bestv)return;
 if(i==N){if(c>bestv)bestv=c;return;}
 ll y=x+D[i];dfs(i+1,y,c+((x<0)!=(y<0)));
 y=x-D[i];dfs(i+1,y,c+((x<0)!=(y<0)));
}
int main(){if(scanf("%d",&N)!=1)return 0;for(int i=0;i<N;i++){ll l;scanf("%lld",&l);D[i]=2*l;}
 dfs(0,1,0);printf("%d\n",bestv);return 0;}
