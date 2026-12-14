#include <bits/stdc++.h>
using namespace std;
int n;
struct Rec{ char a,b,c; int prop; vector<char> r; };
vector<Rec> recs;
int id(char x){return x-'A';}

struct Dinic{
    struct E{int to,cap,rev;};
    vector<vector<E>> g; vector<int> level,it;
    Dinic(int N):g(N),level(N),it(N){}
    void add(int u,int v,int c){
        g[u].push_back({v,c,(int)g[v].size()});
        g[v].push_back({u,0,(int)g[u].size()-1});
    }
    bool bfs(int s,int t){
        fill(level.begin(),level.end(),-1);
        queue<int>q;level[s]=0;q.push(s);
        while(!q.empty()){int u=q.front();q.pop();
            for(auto&e:g[u]) if(e.cap>0&&level[e.to]<0){level[e.to]=level[u]+1;q.push(e.to);}}
        return level[t]>=0;
    }
    int dfs(int u,int t,int f){
        if(u==t)return f;
        for(int&i=it[u];i<(int)g[u].size();i++){
            E&e=g[u][i];
            if(e.cap>0&&level[e.to]==level[u]+1){
                int d=dfs(e.to,t,min(f,e.cap));
                if(d>0){e.cap-=d;g[e.to][e.rev].cap+=d;return d;}
            }
        }
        return 0;
    }
    int maxflow(int s,int t){
        int flow=0;
        while(bfs(s,t)){fill(it.begin(),it.end(),0);int f;
            while((f=dfs(s,t,1e9))>0)flow+=f;}
        return flow;
    }
};

bool feasible(int hr,int hw,int hrm, vector<int>&hand){
    int owner[21];
    for(int i=0;i<21;i++) owner[i]=-1;
    for(int x:hand) owner[x]=1;
    owner[hr]=21; owner[hw]=21; owner[hrm]=21;
    for(const auto& R:recs){
        int sug[3]={id(R.a),id(R.b),id(R.c)};
        int p=R.prop; int resp[3]; int q=p;
        for(int t=0;t<3;t++){q=q%4+1;resp[t]=q;}
        for(int t=0;t<(int)R.r.size();t++){
            char ch=R.r[t]; int pl=resp[t];
            if(ch=='-'){
                for(int s:sug) if(owner[s]==pl) return false;
            } else if(ch=='*'){
            } else {
                int c=id(ch);
                if(owner[c]==21) return false;
                if(owner[c]!=-1 && owner[c]!=pl) return false;
                owner[c]=pl;
            }
        }
    }
    vector<int> cards;
    for(int c=0;c<21;c++) if(owner[c]==-1) cards.push_back(c);
    bool forbid[21][4]={};
    for(const auto& R:recs){
        int sug[3]={id(R.a),id(R.b),id(R.c)};
        int p=R.prop; int resp[3]; int q=p;
        for(int t=0;t<3;t++){q=q%4+1;resp[t]=q;}
        for(int t=0;t<(int)R.r.size();t++) if(R.r[t]=='-'){
            for(int s:sug) forbid[s][resp[t]]=true;
        }
    }
    int K=cards.size();
    int S=0, T=K+4;
    Dinic din(T+1);
    for(int i=0;i<K;i++){
        din.add(S,1+i,1);
        int c=cards[i];
        for(int pl=2;pl<=4;pl++){
            if(owner[c]!=-1 && owner[c]!=pl) continue;
            if(forbid[c][pl]) continue;
            din.add(1+i,K+pl,1);
        }
    }
    for(int pl=2;pl<=4;pl++) din.add(K+pl,T,5);
    int flow=din.maxflow(S,T);
    if(flow!=K) return false;
    for(const auto& R:recs){
        int sug[3]={id(R.a),id(R.b),id(R.c)};
        int p=R.prop; int resp[3]; int q=p;
        for(int t=0;t<3;t++){q=q%4+1;resp[t]=q;}
        for(int t=0;t<(int)R.r.size();t++) if(R.r[t]=='*'){
            int pl=resp[t]; bool ok=false;
            for(int s:sug){
                if(owner[s]==pl){ok=true;break;}
                if(owner[s]==-1 && !forbid[s][pl]){ok=true;break;}
            }
            if(!ok) return false;
        }
    }
    return true;
}
int main(){
    scanf("%d",&n);
    vector<int> hand(5);
    for(int i=0;i<5;i++){ char s[4]; scanf("%s",s); hand[i]=id(s[0]); }
    recs.resize(n);
    char line[1000];
    scanf("%*c");
    for(int i=0;i<n;i++){
        cin.getline(line,1000);
        stringstream ss(line);
        string tok;
        vector<string> toks;
        while(ss>>tok) toks.push_back(tok);
        recs[i].a=toks[0][0];recs[i].b=toks[1][0];recs[i].c=toks[2][0];
        for(int t=3;t<(int)toks.size();t++) recs[i].r.push_back(toks[t][0]);
        recs[i].prop=i%4+1;
    }
    vector<int> fr,fw,fm;
    for(int r=0;r<6;r++) for(int w=6;w<12;w++) for(int rm=12;rm<21;rm++){
        bool inh=false;
        for(int x:hand) if(x==r||x==w||x==rm) inh=true;
        if(inh) continue;
        if(feasible(r,w,rm,hand)){ fr.push_back(r); fw.push_back(w); fm.push_back(rm); }
    }
    char ans[3]={'?','?','?'};
    if(!fr.empty() && *min_element(fr.begin(),fr.end())==*max_element(fr.begin(),fr.end())) ans[0]='A'+fr[0];
    if(!fw.empty() && *min_element(fw.begin(),fw.end())==*max_element(fw.begin(),fw.end())) ans[1]='A'+fw[0];
    if(!fm.empty() && *min_element(fm.begin(),fm.end())==*max_element(fm.begin(),fm.end())) ans[2]='A'+fm[0];
    printf("%c%c%c\n",ans[0],ans[1],ans[2]);
    return 0;
}
// Time: O(6*6*9 * flow), Memory: O(21)
