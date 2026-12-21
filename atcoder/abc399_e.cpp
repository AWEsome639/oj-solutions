#include <bits/stdc++.h>
using namespace std;
int main(){
 int n; string s,t; cin>>n>>s>>t;
 int mp[26]; fill(mp,mp+26,-1); bool bad=false;
 for(int i=0;i<n;i++){int c=s[i]-'a',d=t[i]-'a'; if(mp[c]==-1)mp[c]=d; else if(mp[c]!=d){bad=true;break;}}
 if(bad){printf("-1\n");return 0;}
 int used=0,E=0; for(int c=0;c<26;c++) if(mp[c]!=-1){used++; if(mp[c]!=c)E++;}
 int indeg[26]={0};
 for(int c=0;c<26;c++) if(mp[c]!=-1 && mp[c]!=c) indeg[mp[c]]++;
 bool inCycle[26]={false};
 for(int c=0;c<26;c++) if(mp[c]!=-1&&mp[c]!=c) inCycle[c]=true;
 queue<int> q; for(int c=0;c<26;c++) if(mp[c]!=-1&&mp[c]!=c&&indeg[c]==0) q.push(c);
 while(!q.empty()){int u=q.front();q.pop(); inCycle[u]=false; int v=mp[u]; if(mp[v]!=-1 && mp[v]!=v){ if(--indeg[v]==0) q.push(v);} }
 int cid[26]; fill(cid,cid+26,-1); int cyc=0;
 for(int c=0;c<26;c++) if(inCycle[c]&&cid[c]==-1){ int u=c; while(cid[u]==-1){cid[u]=cyc; u=mp[u];} cyc++; }
 vector<char> hasIn(cyc,0);
 for(int c=0;c<26;c++) if(mp[c]!=-1&&mp[c]!=c&&!inCycle[c]&&inCycle[mp[c]]&&cid[mp[c]]!=-1) hasIn[cid[mp[c]]]=1;
 int inc=0; for(int i=0;i<cyc;i++) if(!hasIn[i]) inc++;
 int indAll[26]={0}; for(int c=0;c<26;c++) if(mp[c]!=-1) indAll[mp[c]]++;
 bool perm=(used==26); if(perm) for(int v=0;v<26;v++) if(indAll[v]!=1) perm=false;
 if(perm && inc>0) printf("-1\n"); else printf("%d\n", E+inc);
 return 0;
}
