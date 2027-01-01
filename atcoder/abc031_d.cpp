#include <bits/stdc++.h>
using namespace std;
int K,N;
vector<string> v, w;
vector<string> ans;
int len_[10];
bool verify(){
    vector<string> s(K+1, string());
    vector<char> got(K+1,0);
    for(int i=0;i<N;i++){
        int pos=0;
        for(char ch: v[i]){
            int d=ch-'0';
            int l=len_[d];
            if(d<1||d>K) return false;
            if(pos+l > (int)w[i].size()) return false;
            string sub=w[i].substr(pos,l);
            if(got[d]){ if(s[d]!=sub) return false; }
            else { s[d]=sub; got[d]=1; }
            pos+=l;
        }
        if(pos!=(int)w[i].size()) return false;
    }
    for(int d=1;d<=K;d++) if(!got[d]) return false;
    for(int d=1;d<=K;d++) ans[d-1]=s[d];
    return true;
}
bool dfs(int d){
    if(d>K) return verify();
    for(int l=1;l<=3;l++){ len_[d]=l; if(dfs(d+1)) return true; }
    return false;
}
int main(){
    if(scanf("%d %d",&K,&N)!=2) return 0;
    v.resize(N); w.resize(N);
    char b1[64], b2[64];
    for(int i=0;i<N;i++){ scanf("%s",b1); v[i]=b1; scanf("%s",b2); w[i]=b2; }
    ans.assign(K,"");
    if(dfs(1)){ for(int i=0;i<K;i++) printf("%s\n", ans[i].c_str()); }
    return 0;
}
