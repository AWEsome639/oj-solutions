#include <bits/stdc++.h>
using namespace std;

static char g[8][10];
static char t[8][10];

static bool settled(){
    for(int i=0;i<8;i++) for(int j=0;j<8;j++) if(t[i][j]!='.') return false;
    return true;
}

static bool collapse(){
    while(true){
        bool mark[8][8]; memset(mark,0,sizeof(mark));
        bool any=false;
        for(int i=0;i<8;i++){
            int j=0;
            while(j<8){
                int k=j;
                while(k<8 && t[i][k]==t[i][j]) k++;
                if(t[i][j]!='.' && k-j>=3){ for(int q=j;q<k;q++) mark[i][q]=true; any=true; }
                j=k;
            }
        }
        for(int j=0;j<8;j++){
            int i=0;
            while(i<8){
                int k=i;
                while(k<8 && t[k][j]==t[i][j]) k++;
                if(t[i][j]!='.' && k-i>=3){ for(int q=i;q<k;q++) mark[q][j]=true; any=true; }
                i=k;
            }
        }
        if(!any) break;
        for(int i=0;i<8;i++) for(int j=0;j<8;j++) if(mark[i][j]) t[i][j]='.';
        for(int j=0;j<8;j++){
            char col[8]; int n=0;
            for(int i=7;i>=0;i--) if(t[i][j]!='.') col[n++]=t[i][j];
            for(int i=7;i>=0;i--){ t[i][j] = (7-i < n) ? col[7-i] : '.'; }
        }
    }
    return settled();
}

int main(){
    ios::sync_with_stdio(false);
    string line;
    while(true){
        // skip blank lines
        do { if(!getline(cin,line)) return 0; while(!line.empty() && (line.back()=='\r')) line.pop_back(); } while(line.empty());
        if(line=="0") return 0;
        for(int j=0;j<8;j++) g[0][j] = (j<(int)line.size()) ? line[j] : '.';
        for(int i=1;i<8;i++){
            while(true){
                if(!getline(cin,line)) return 0;
                while(!line.empty() && line.back()=='\r') line.pop_back();
                if(!line.empty()) break;
            }
            for(int j=0;j<8;j++) g[i][j] = (j<(int)line.size()) ? line[j] : '.';
        }
        bool ok=false;
        int dx[2]={0,1}, dy[2]={1,0};
        for(int i=0;i<8 && !ok;i++) for(int j=0;j<8 && !ok;j++) for(int d=0;d<2;d++){
            int ni=i+dx[d], nj=j+dy[d];
            if(ni>=8||nj>=8) continue;
            if(g[i][j]==g[ni][nj]) continue;
            memcpy(t,g,sizeof(g));
            swap(t[i][j], t[ni][nj]);
            if(collapse()){ ok=true; break; }
        }
        cout << (ok?"Yes":"No") << "\n";
    }
    return 0;
}
