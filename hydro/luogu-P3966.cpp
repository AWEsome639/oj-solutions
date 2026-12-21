#include <bits/stdc++.h>
using namespace std;
const int MAXNODE=1000005;
static int ch[MAXNODE][26];
static int fail_[MAXNODE];
static int cnt[MAXNODE];
static int q[MAXNODE];
int main(){
 int N; if(scanf("%d",&N)!=1) return 0;
 vector<string> w(N); vector<int> term(N); int tot=0;
 for(int i=0;i<N;i++){ char buf[1000005]; scanf("%s",buf); w[i]=buf; int u=0;
   for(char c: w[i]){ int x=c-'a'; if(!ch[u][x]) ch[u][x]=++tot; u=ch[u][x]; }
   term[i]=u;
 }
 int head=0,tail=0;
 for(int c=0;c<26;c++){ int v=ch[0][c]; if(v){ fail_[v]=0; q[tail++]=v; } }
 while(head<tail){ int u=q[head++]; for(int c=0;c<26;c++){ int v=ch[u][c]; if(v){ fail_[v]=ch[fail_[u]][c]; q[tail++]=v; } else ch[u][c]=ch[fail_[u]][c]; } }
 for(int i=0;i<N;i++){ int u=0; for(char c: w[i]){ u=ch[u][c-'a']; cnt[u]++; } }
 for(int i=tail-1;i>=0;i--){ int u=q[i]; cnt[fail_[u]]+=cnt[u]; }
 string out; out.reserve(N*8);
 for(int i=0;i<N;i++){ out+=to_string(cnt[term[i]]); out+='\n'; }
 fputs(out.c_str(),stdout);
 return 0;
}
