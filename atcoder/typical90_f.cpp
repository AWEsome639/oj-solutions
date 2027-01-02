#include <bits/stdc++.h>
using namespace std;
int main(){int N,K;scanf("%d %d",&N,&K);char buf[100005];scanf("%s",buf);string S=buf;
 vector<array<int,26>> nxt(N+1);
 for(int c=0;c<26;c++)nxt[N][c]=-1;
 for(int i=N-1;i>=0;i--){nxt[i]=nxt[i+1];nxt[i][S[i]-'a']=i;}
 string res;int cur=0;
 for(int i=0;i<K;i++){
   int remain=K-i;
   for(int c=0;c<26;c++){
     int p=nxt[cur][c];
     if(p>=0&&p<=N-remain){res+=('a'+c);cur=p+1;break;}
   }
 }
 printf("%s\n",res.c_str());return 0;}
