#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n,k; cin>>n>>k;
    vector<int> par(n+1), lab(n+1);
    vector<vector<int>> ch(n+1);
    for(int i=1;i<=n;i++){
        char c; int p; cin>>c>>p;
        lab[i]=c-'A'; par[i]=p;
        if(p) ch[p].push_back(i);
    }
    const int MAXN = 1000005;
    vector<array<int,26>> nxt(MAXN);
    vector<int> fail(MAXN), term(k);
    int tot=1;
    for(int q=0;q<k;q++){
        string s; cin>>s;
        reverse(s.begin(),s.end());
        int v=1;
        for(char c:s){
            int x=c-'A';
            if(!nxt[v][x]) nxt[v][x]=++tot;
            v=nxt[v][x];
        }
        term[q]=v;
    }
    queue<int> que;
    for(int x=0;x<26;x++){
        if(nxt[1][x]){ fail[nxt[1][x]]=1; que.push(nxt[1][x]); }
        else nxt[1][x]=1;
    }
    while(!que.empty()){
        int u=que.front(); que.pop();
        for(int x=0;x<26;x++){
            int v=nxt[u][x];
            if(v){ fail[v]=nxt[fail[u]][x]; que.push(v); }
            else nxt[u][x]=nxt[fail[u]][x];
        }
    }
    vector<long long> cnt(tot+1,0);
    vector<int> state(n+1,0);
    state[1]=nxt[1][lab[1]];
    cnt[state[1]]++;
    vector<int> stk; stk.push_back(1);
    while(!stk.empty()){
        int u=stk.back(); stk.pop_back();
        for(int v:ch[u]){
            state[v]=nxt[state[u]][lab[v]];
            cnt[state[v]]++;
            stk.push_back(v);
        }
    }
    vector<vector<int>> fch(tot+1);
    for(int v=2;v<=tot;v++) fch[fail[v]].push_back(v);
    vector<int> order; order.reserve(tot);
    stk.clear(); stk.push_back(1);
    while(!stk.empty()){
        int u=stk.back(); stk.pop_back();
        order.push_back(u);
        for(int v:fch[u]) stk.push_back(v);
    }
    for(int i=(int)order.size()-1;i>=0;i--){
        int u=order[i];
        for(int v:fch[u]) cnt[u]+=cnt[v];
    }
    for(int q=0;q<k;q++) cout<<cnt[term[q]]<<"\n";
    return 0;
}
// Time: O(n + total query length), Memory: O(26 * total query length)
