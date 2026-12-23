#include <bits/stdc++.h>
using namespace std;
static string solve_one(int n){
    if(n==1) return "1";
    vector<int> par(n,-2);
    vector<char> dig(n,0);
    vector<char> vis(n,0);
    queue<int> q;
    int r=1%n;
    if(r==0) return "1";
    vis[r]=1; par[r]=-1; dig[r]='1'; q.push(r);
    int target=-1;
    while(!q.empty() && target==-1){
        int u=q.front(); q.pop();
        for(int k=0;k<2;k++){
            int v=(u*10+k)%n;
            if(!vis[v]){
                vis[v]=1; par[v]=u; dig[v]=char('0'+k);
                if(v==0){ target=0; break; }
                q.push(v);
            }
        }
    }
    string res;
    int cur=target;
    while(cur!=-1){
        res.push_back(dig[cur]);
        cur=par[cur];
    }
    reverse(res.begin(),res.end());
    return res;
}
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(int &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v;return true;}
int main(){
    int T; if(!readint(T)) return 0;
    unordered_map<int,string> cache;
    string out; out.reserve(T*22);
    for(int i=0;i<T;i++){
        int n; readint(n);
        auto it=cache.find(n);
        if(it==cache.end()){
            string s=solve_one(n);
            it=cache.emplace(n,move(s)).first;
        }
        out+=it->second; out+='\n';
    }
    fwrite(out.data(),1,out.size(),stdout);
    return 0;
}
