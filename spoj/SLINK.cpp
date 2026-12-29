#include <bits/stdc++.h>
using namespace std;

// SPOJ SLINK - Slink (Slitherlink, every cell numbered 0..3)
// Constraint propagation + DSU (no premature sub-loop) + backtracking.

struct Solver {
    int r, c;
    vector<vector<int>> clue;      // r x c
    int NV, NE, NC;
    // edges
    vector<int> eu, ev;            // endpoint vertex ids
    vector<array<int,2>> ecell;    // adjacent cell ids (-1 if none)
    vector<vector<int>> cellEdges; // per cell 4 edge ids
    vector<vector<int>> vertEdges; // per vertex incident edge ids
    vector<vector<int>> H, V;      // H[i][j] horiz edge id (i:0..r, j:0..c-1); V[i][j] vert (i:0..r-1, j:0..c)
    vector<int> state;             // -1 unknown, 0 off, 1 on
    int unknownCount;
    // DSU over vertices (ON connectivity), undoable
    vector<int> parent, sz;
    bool cycleClosed;
    // trail
    struct Change { int type, a, b; }; // type0 state(a=edge,b=old), type1 dsu(a=root,b=child), type2 cycle(b=old)
    vector<Change> trail;

    int find(int x){ while(parent[x]!=x) x=parent[x]; return x; }

    void setEdge(int e, int val){
        if(state[e]==val) return;
        trail.push_back({0,e,state[e]});
        if(state[e]==-1) unknownCount--;
        state[e]=val;
        if(val==1){
            int a=find(eu[e]), b=find(ev[e]);
            if(a==b){
                trail.push_back({2,0,(int)cycleClosed});
                cycleClosed=true;
            } else {
                if(sz[a]<sz[b]) swap(a,b);
                parent[b]=a; sz[a]+=sz[b];
                trail.push_back({1,a,b});
            }
        }
    }
    void undo(size_t snap){
        while(trail.size()>snap){
            Change ch=trail.back(); trail.pop_back();
            if(ch.type==0){ state[ch.a]=ch.b; }
            else if(ch.type==1){ parent[ch.b]=ch.b; sz[ch.a]-=sz[ch.b]; }
            // type2 cycle handled via saved flag
        }
    }

    void build(){
        NC=r*c; NV=(r+1)*(c+1);
        H.assign(r+1, vector<int>(c,-1));
        V.assign(r, vector<int>(c+1,-1));
        cellEdges.assign(NC, {});
        vertEdges.assign(NV, {});
        eu.clear(); ev.clear(); ecell.clear();
        auto vid=[&](int i,int j){ return i*(c+1)+j; };
        auto cid=[&](int i,int j){ return i*c+j; };
        auto addEdge=[&](int u,int v,int c1,int c2){
            int id=(int)eu.size();
            eu.push_back(u); ev.push_back(v);
            ecell.push_back({c1,c2});
            vertEdges[u].push_back(id);
            vertEdges[v].push_back(id);
            if(c1>=0) cellEdges[c1].push_back(id);
            if(c2>=0) cellEdges[c2].push_back(id);
            return id;
        };
        // horizontal edges: vertex row i (0..r), gap j (0..c-1)
        for(int i=0;i<=r;i++) for(int j=0;j<c;j++){
            int c1 = (i>0)? cid(i-1,j) : -1;
            int c2 = (i<r)? cid(i,j) : -1;
            H[i][j]=addEdge(vid(i,j), vid(i,j+1), c1, c2);
        }
        // vertical edges: gap i (0..r-1), vertex col j (0..c)
        for(int i=0;i<r;i++) for(int j=0;j<=c;j++){
            int c1 = (j>0)? cid(i,j-1) : -1;
            int c2 = (j<c)? cid(i,j) : -1;
            V[i][j]=addEdge(vid(i,j), vid(i+1,j), c1, c2);
        }
        NE=(int)eu.size();
        state.assign(NE,-1);
        unknownCount=NE;
        parent.resize(NV); sz.assign(NV,1);
        for(int i=0;i<NV;i++) parent[i]=i;
        cycleClosed=false;
        trail.clear();
    }

    bool propagate(){
        bool changed=true;
        while(changed){
            changed=false;
            if(cycleClosed){
                for(int e=0;e<NE;e++) if(state[e]==-1){ setEdge(e,0); changed=true; }
            }
            // cells
            for(int id=0;id<NC;id++){
                int k=clue[id/c][id%c];
                int on=0, unk=0;
                for(int e: cellEdges[id]){ if(state[e]==1) on++; else if(state[e]==-1) unk++; }
                if(on>k || on+unk<k) return false;
                if(unk>0){
                    if(on==k){ for(int e: cellEdges[id]) if(state[e]==-1){ setEdge(e,0); changed=true; } }
                    else if(on+unk==k){ for(int e: cellEdges[id]) if(state[e]==-1){ setEdge(e,1); changed=true; } }
                }
            }
            // vertices
            for(int v=0;v<NV;v++){
                int on=0, unk=0, lastU=-1;
                for(int e: vertEdges[v]){ if(state[e]==1) on++; else if(state[e]==-1){ unk++; lastU=e; } }
                if(on>2) return false;
                if(on==2){
                    if(unk>0){ for(int e: vertEdges[v]) if(state[e]==-1){ setEdge(e,0); changed=true; } }
                } else if(on==1){
                    if(unk==0) return false;
                    if(unk==1){ setEdge(lastU,1); changed=true; }
                } else { // on==0
                    if(unk<=1 && unk>0){ for(int e: vertEdges[v]) if(state[e]==-1){ setEdge(e,0); changed=true; } }
                }
            }
        }
        return true;
    }

    bool checkSolution(){
        if(unknownCount!=0 || !cycleClosed) return false;
        for(int id=0;id<NC;id++){
            int k=clue[id/c][id%c], on=0;
            for(int e: cellEdges[id]) if(state[e]==1) on++;
            if(on!=k) return false;
        }
        int root=-1, cnt=0;
        for(int v=0;v<NV;v++){
            int deg=0; for(int e: vertEdges[v]) if(state[e]==1) deg++;
            if(deg!=0 && deg!=2) return false;
            if(deg==2){ int f=find(v); if(root==-1) root=f; else if(f!=root) return false; cnt++; }
        }
        if(cnt==0) return false;
        return true;
    }

    int pickUnknown(){
        // choose unknown edge in the cell with fewest unknowns (most constrained)
        int best=-1, bestUnk=99;
        for(int id=0;id<NC;id++){
            int unk=0, firstU=-1;
            for(int e: cellEdges[id]) if(state[e]==-1){ unk++; if(firstU<0) firstU=e; }
            if(unk>0 && unk<bestUnk){ bestUnk=unk; best=firstU; if(unk==1) break; }
        }
        if(best>=0) return best;
        for(int e=0;e<NE;e++) if(state[e]==-1) return e;
        return -1;
    }

    bool dfs(){
        if(!propagate()) return false;
        if(unknownCount==0) return checkSolution();
        int e=pickUnknown();
        if(e<0) return checkSolution();
        // try ON
        size_t snap=trail.size(); int sU=unknownCount; bool sC=cycleClosed;
        setEdge(e,1);
        if(dfs()) return true;
        undo(snap); unknownCount=sU; cycleClosed=sC;
        // try OFF
        snap=trail.size();
        setEdge(e,0);
        if(dfs()) return true;
        undo(snap); unknownCount=sU; cycleClosed=sC;
        return false;
    }

    bool solve(){ build(); return dfs(); }

    vector<string> render(){
        // grid rows 0..2r, cols 0..2c ; even col width1, odd col width3
        auto vid=[&](int i,int j){ return i*(c+1)+j; };
        vector<string> rows;
        for(int gi=0; gi<=2*r; gi++){
            string s;
            for(int gj=0; gj<=2*c; gj++){
                if(gi%2==1 && gj%2==1){
                    int d=clue[gi/2][gj/2];
                    s += ' '; s += char('0'+d); s += ' ';
                } else if(gi%2==0 && gj%2==1){
                    int e=H[gi/2][gj/2];
                    s += (state[e]==1)? "---" : "   ";
                } else if(gi%2==1 && gj%2==0){
                    int e=V[gi/2][gj/2];
                    s += (state[e]==1)? '|' : ' ';
                } else {
                    int i=gi/2, j=gj/2;
                    bool L=false,R=false,U=false,D=false;
                    if(j>0 && state[H[i][j-1]]==1) L=true;
                    if(j<c && state[H[i][j]]==1) R=true;
                    if(i>0 && state[V[i-1][j]]==1) U=true;
                    if(i<r && state[V[i][j]]==1) D=true;
                    int deg=L+R+U+D;
                    char ch=' ';
                    if(deg==0) ch=' ';
                    else if(L&&R&&!U&&!D) ch='-';
                    else if(U&&D&&!L&&!R) ch='|';
                    else ch='+';
                    s += ch;
                }
            }
            rows.push_back(s);
        }
        int innerW = (c+1)*1 + c*3;
        int W = innerW + 4;
        vector<string> out;
        out.push_back(string(W,'#'));
        out.push_back("#" + string(W-2,' ') + "#");
        for(auto &s: rows) out.push_back("# " + s + " #");
        out.push_back("#" + string(W-2,' ') + "#");
        out.push_back(string(W,'#'));
        return out;
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int r,c;
    int caseNo=0;
    string line;
    while(cin>>r>>c){
        if(r==0 && c==0) break;
        getline(cin,line); // consume rest of header line
        Solver S; S.r=r; S.c=c; S.clue.assign(r, vector<int>(c,0));
        for(int i=0;i<r;i++){
            // read a non-empty line containing digits
            string s;
            while(getline(cin,s)){
                bool has=false; for(char ch: s) if(ch>='0'&&ch<='9'){has=true;break;}
                if(has) break;
            }
            int j=0;
            for(char ch: s){ if(ch>='0'&&ch<='9'){ if(j<c) S.clue[i][j++]=ch-'0'; } }
        }
        S.solve();
        auto out=S.render();
        cout << (++caseNo) << "\n";
        for(auto &s: out) cout << s << "\n";
    }
    return 0;
}
