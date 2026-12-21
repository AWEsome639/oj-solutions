#include <bits/stdc++.h>
using namespace std;
int main(){int N,M;scanf("%d %d",&N,&M);vector<string>S(N);for(int i=0;i<N;i++)cin>>S[i];set<string> st;
 for(int i=0;i+M<=N;i++)for(int j=0;j+M<=N;j++){string t;for(int r=0;r<M;r++)t+=S[i+r].substr(j,M);st.insert(t);}printf("%d\n",(int)st.size());return 0;}
