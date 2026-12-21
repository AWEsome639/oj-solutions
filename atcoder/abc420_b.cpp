#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<string>S(N);for(int i=0;i<N;i++)cin>>S[i];vector<int>sc(N,0);
 for(int j=0;j<M;j++){int x=0;for(int i=0;i<N;i++)if(S[i][j]=='0')x++;int y=N-x;
   for(int i=0;i<N;i++){if(x==0||y==0)sc[i]++;else if(x<y){if(S[i][j]=='0')sc[i]++;}else{if(S[i][j]=='1')sc[i]++;}}}
 int mx=*max_element(sc.begin(),sc.end());bool first=true;for(int i=0;i<N;i++)if(sc[i]==mx){if(!first)printf(" ");printf("%d",i+1);first=false;}printf("\n");return 0;}
