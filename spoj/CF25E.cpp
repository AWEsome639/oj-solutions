#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
static char rbuf[1<<16]; static int rpos=0, rlen=0;
static inline int gc(){
    if(rpos>=rlen){ rlen=(int)fread(rbuf,1,sizeof(rbuf),stdin); rpos=0; if(rlen<=0) return -1; }
    return (unsigned char)rbuf[rpos++];
}
static bool readTok(string &s){
    int c=gc();
    while(c!=-1 && (c==' '||c=='\n'||c=='\r'||c=='\t')) c=gc();
    if(c==-1) return false;
    s.clear();
    while(c!=-1 && c>' '){ s.push_back((char)c); c=gc(); }
    return !s.empty();
}
static void buildFail(const string &p, vector<int> &f){
    int m=(int)p.size();
    f.assign(m,0);
    for(int i=1;i<m;i++){
        int k=f[i-1];
        while(k>0 && p[i]!=p[k]) k=f[k-1];
        if(p[i]==p[k]) k++;
        f[i]=k;
    }
}
static bool isSub(const string &pat, const string &txt){
    if(pat.size()>txt.size()) return false;
    vector<int> f; buildFail(pat,f);
    int k=0, m=(int)pat.size();
    for(int i=0;i<(int)txt.size();i++){
        while(k>0 && txt[i]!=pat[k]) k=f[k-1];
        if(txt[i]==pat[k]) k++;
        if(k==m) return true;
    }
    return false;
}
static int overlapLen(const string &a, const string &b){
    vector<int> f; buildFail(b,f);
    int k=0, m=(int)b.size();
    for(int i=0;i<(int)a.size();i++){
        while(k>0 && a[i]!=b[k]) k=f[k-1];
        if(a[i]==b[k]) k++;
        if(k==m){
            if(i==(int)a.size()-1) return m;
            k=f[k-1];
        }
    }
    return k;
}
int main(){
    string s[3];
    while(true){
        if(!readTok(s[0])) break;
        if(!readTok(s[1]) || !readTok(s[2])) break;
        int rem[3]={0,0,0};
        for(int i=0;i<3;i++)
            for(int j=0;j<3;j++){
                if(i==j) continue;
                if(s[i].size()>s[j].size()) continue;
                if(s[i].size()==s[j].size()){
                    if(j<i && s[i]==s[j]) rem[i]=1;
                    continue;
                }
                if(isSub(s[i],s[j])) rem[i]=1;
            }
        vector<int> keep;
        for(int i=0;i<3;i++) if(!rem[i]) keep.push_back(i);
        int m=(int)keep.size();
        long long best=(long long)4e18;
        if(m==0){
            best=(long long)s[0].size();
        } else {
            vector<int> perm(m);
            for(int i=0;i<m;i++) perm[i]=i;
            do{
                string cur=s[keep[perm[0]]];
                long long tot=(long long)cur.size();
                for(int t=1;t<m;t++){
                    const string &nx=s[keep[perm[t]]];
                    int ov=overlapLen(cur,nx);
                    tot += (long long)nx.size()-ov;
                    cur += nx.substr((size_t)ov);
                }
                if(tot<best) best=tot;
            } while(next_permutation(perm.begin(),perm.end()));
        }
        printf("%lld\n", best);
    }
    return 0;
}
