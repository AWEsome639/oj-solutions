#include <bits/stdc++.h>
using namespace std;
int N,X;
vector<int> zig(const vector<int>& L, int c){
    int m=L.size(); vector<int> out; out.reserve(m);
    out.push_back(L[c]);
    int l=c-1, r=c+1; bool goRight=true;
    while(l>=0 || r<m){
        if(goRight && r<m){ out.push_back(L[r]); r++; }
        else if(l>=0){ out.push_back(L[l]); l--; }
        else { out.push_back(L[r]); r++; }
        goRight = !goRight;
    }
    return out;
}
int happy(const vector<int>& P){
    vector<int> tails;
    for(int i=0;i+1<(int)P.size();i++){
        int v=abs(P[i]-P[i+1]);
        auto it=lower_bound(tails.begin(),tails.end(),v);
        if(it==tails.end()) tails.push_back(v); else *it=v;
    }
    return (int)tails.size();
}
int main(){
    if(scanf("%d %d",&N,&X)!=2) return 1;
    vector<int> full(N); for(int i=0;i<N;i++) full[i]=i+1;
    vector<int> R; for(int i=0;i<N;i++) if(full[i]!=X) R.push_back(full[i]);
    vector<vector<int>> cands;
    cands.push_back(zig(full, X-1));
    int m=R.size();
    for(int d=-1;d<=1;d++){
        int c=m/2+d; if(c<0||c>=m) continue;
        vector<int> P; P.push_back(X);
        vector<int> tail=zig(R,c);
        P.insert(P.end(), tail.begin(), tail.end());
        cands.push_back(P);
    }
    // also: X first, then zigzag of whole but skipping
    int bi=0, bh=-1;
    for(int i=0;i<(int)cands.size();i++){
        int h=happy(cands[i]);
        if(h>bh){ bh=h; bi=i; }
    }
    for(int i=0;i<N;i++) printf("%d%c", cands[bi][i], i==N-1?'\n':' ');
    return 0;
}
