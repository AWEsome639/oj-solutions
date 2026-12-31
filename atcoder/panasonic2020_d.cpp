#include <bits/stdc++.h>
using namespace std;
int N;char buf[16];
void dfs(int pos,int mx){
 if(pos==N){buf[N]=0;printf("%s\n",buf);return;}
 for(int c=0;c<=mx;c++){buf[pos]='a'+c;dfs(pos+1,max(mx,c+1));}}
int main(){scanf("%d",&N);buf[0]='a';dfs(1,1);return 0;}
