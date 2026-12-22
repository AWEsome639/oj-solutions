#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;vector<vector<int>> recv(N+1);for(int i=1;i<=N;i++){int K;scanf("%d",&K);for(int j=0;j<K;j++){int a;scanf("%d",&a);recv[a].push_back(i);}}
 string out;for(int i=1;i<=N;i++){out+=to_string(recv[i].size());for(int v:recv[i]){out+=' ';out+=to_string(v);}out+='\n';}
 fputs(out.c_str(),stdout);return 0;}
