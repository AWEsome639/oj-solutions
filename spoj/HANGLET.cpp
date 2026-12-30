#include <bits/stdc++.h>
using namespace std;

enum Op { OP_AND, OP_OR, OP_XOR, OP_NOT, OP_MOV, OP_SET, OP_RANDOM, OP_JMP, OP_JZ, OP_STOP };
struct Ins { Op op; int a=0,b=0,c=0; };

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        int n; cin>>n;
        vector<Ins> ins(n);
        vector<string> ts;
        for(int i=0;i<n;i++){
            string s; cin>>s;
            if(s=="AND"){ int a,b;cin>>a>>b; ins[i]={OP_AND,a,b,0}; }
            else if(s=="OR"){ int a,b;cin>>a>>b; ins[i]={OP_OR,a,b,0}; }
            else if(s=="XOR"){ int a,b;cin>>a>>b; ins[i]={OP_XOR,a,b,0}; }
            else if(s=="NOT"){ int a;cin>>a; ins[i]={OP_NOT,a,0,0}; }
            else if(s=="MOV"){ int a,b;cin>>a>>b; ins[i]={OP_MOV,a,b,0}; }
            else if(s=="SET"){ int a,c;cin>>a>>c; ins[i]={OP_SET,a,0,c}; }
            else if(s=="RANDOM"){ int a;cin>>a; ins[i]={OP_RANDOM,a,0,0}; }
            else if(s=="JMP"){ int x;cin>>x; ins[i]={OP_JMP,x,0,0}; }
            else if(s=="JZ"){ int x,a;cin>>x>>a; ins[i]={OP_JZ,x,a,0}; }
            else if(s=="STOP"){ ins[i]={OP_STOP}; }
        }
        // dependency edges dest -> source read
        vector<vector<int>> dep(32);
        for(auto &I: ins){
            if(I.op==OP_AND||I.op==OP_OR||I.op==OP_XOR||I.op==OP_MOV){
                dep[I.a].push_back(I.b);
            }
        }
        bool relevant[32]={};
        queue<int> q;
        for(auto &I: ins) if(I.op==OP_JZ && !relevant[I.b]){ relevant[I.b]=true; q.push(I.b); }
        while(!q.empty()){
            int u=q.front(); q.pop();
            for(int v: dep[u]) if(!relevant[v]){ relevant[v]=true; q.push(v); }
        }
        int k=0; int pos[32]; fill(pos,pos+32,-1);
        for(int r=0;r<32;r++) if(relevant[r]) pos[r]=k++;
        int S = 1<<k;
        int N = n*S;
        vector<int> dist(N,-1);
        vector<int> que; que.reserve(N);
        for(int m=0;m<S;m++){ int id=m; dist[id]=0; que.push_back(id); }
        size_t head=0;
        int ans=-1;
        while(head<que.size()){
            int id=que[head++];
            int pc=id/S, m=id%S;
            int d=dist[id];
            const Ins &I=ins[pc];
            if(I.op==OP_STOP){ ans=d+1; break; }
            auto push=[&](int npc,int nm){
                int nid=npc*S+nm;
                if(dist[nid]==-1){ dist[nid]=d+1; que.push_back(nid); }
            };
            if(I.op==OP_JMP){ push(I.a,m); }
            else if(I.op==OP_JZ){
                int bit=pos[I.b];
                int val=(m>>bit)&1;
                int npc = (val==0)? I.a : pc+1;
                push(npc,m);
            }
            else if(I.op==OP_RANDOM){
                int bit=pos[I.a];
                if(bit<0){ push(pc+1,m); }
                else { push(pc+1, m & ~(1<<bit)); push(pc+1, m | (1<<bit)); }
            }
            else if(I.op==OP_SET){
                int bit=pos[I.a];
                int nm=m;
                if(bit>=0){ if(I.c) nm|=1<<bit; else nm&=~(1<<bit); }
                push(pc+1,nm);
            }
            else if(I.op==OP_NOT){
                int bit=pos[I.a];
                int nm=m;
                if(bit>=0) nm ^= (1<<bit);
                push(pc+1,nm);
            }
            else if(I.op==OP_MOV){
                int ba=pos[I.a], bb=pos[I.b];
                int nm=m;
                if(ba>=0){
                    int val;
                    if(bb>=0) val=(m>>bb)&1; else val=0; // shouldn't happen
                    if(val) nm|=1<<ba; else nm&=~(1<<ba);
                }
                push(pc+1,nm);
            }
            else if(I.op==OP_AND||I.op==OP_OR||I.op==OP_XOR){
                int ba=pos[I.a], bb=pos[I.b];
                int nm=m;
                if(ba>=0){
                    int va=(m>>ba)&1;
                    int vb=(bb>=0)?((m>>bb)&1):0;
                    int vr=0;
                    if(I.op==OP_AND) vr=va&vb;
                    else if(I.op==OP_OR) vr=va|vb;
                    else vr=va^vb;
                    if(vr) nm|=1<<ba; else nm&=~(1<<ba);
                }
                push(pc+1,nm);
            }
        }
        if(ans<0) cout<<"HANGS\n"; else cout<<ans<<"\n";
    }
    return 0;
}
