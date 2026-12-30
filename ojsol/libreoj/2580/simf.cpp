#include <bits/stdc++.h>
using namespace std;
using i128=__int128;
int main(int argc,char**argv){
    string fn=argv[1]; ifstream f(fn); string line; vector<string> lines;
    while(getline(f,line)){while(!line.empty()&&(line.back()=='\r'||line.back()==' '))line.pop_back(); if(!line.empty())lines.push_back(line);}
    vector<long long> reg(26,0); {stringstream ss(lines[0]);int x;for(int i=0;i<26;i++){ss>>x;reg[i]=x;}}
    struct C{int type,a,b,imm;}; vector<C> cmds; vector<long long> immv;
    for(int i=1;i<(int)lines.size();i++){
        stringstream ss(lines[i]); string op; ss>>op;
        if(op=="ADD"){string a,b;ss>>a>>b; cmds.push_back({0,a[0]-65,b[0]-65,0});}
        else if(op=="IF"){string r,lt,g,ln; long long t; int l2; ss>>r>>lt>>t>>g>>ln>>l2; cmds.push_back({1,r[0]-65,0,l2}); immv.push_back(t);}
        else {string r;ss>>r; cmds.push_back({2,r[0]-65,0,0});}
    }
    int ifIdx=-1,prIdx=-1;
    for(int i=0;i<(int)cmds.size();i++){if(cmds[i].type==1)ifIdx=i; if(cmds[i].type==2)prIdx=i;}
    int cr=cmds[ifIdx].a; long long T=immv[0]; int target=cmds[ifIdx].imm-2; int out=cmds[prIdx].a;
    for(int i=0;i<ifIdx;i++) if(cmds[i].type==0) reg[cmds[i].a]+=reg[cmds[i].b];
    // row-order M
    i128 M[26][26]={};
    for(int i=0;i<26;i++) M[i][i]=1;
    for(int i=target;i<ifIdx;i++){
        if(cmds[i].type!=0) continue;
        int a=cmds[i].a,b=cmds[i].b;
        for(int j=0;j<26;j++) M[a][j]+=M[b][j];
    }
    auto apply=[&](long long k, i128 *out){
        i128 res[26]; for(int i=0;i<26;i++)res[i]=reg[i];
        i128 B[26][26]; for(int i=0;i<26;i++)for(int j=0;j<26;j++)B[i][j]=M[i][j];
        while(k){ if(k&1){ i128 nv[26]={}; for(int a=0;a<26;a++){i128 s=0;for(int b=0;b<26;b++)s+=B[a][b]*res[b];nv[a]=s;} for(int i=0;i<26;i++)res[i]=nv[i];} k>>=1; if(k){i128 NB[26][26]={};for(int i=0;i<26;i++)for(int t=0;t<26;t++)if(B[i][t])for(int j=0;j<26;j++)NB[i][j]+=B[i][t]*B[t][j]; for(int i=0;i<26;i++)for(int j=0;j<26;j++)B[i][j]=NB[i][j];} }
        for(int i=0;i<26;i++)out[i]=res[i];
    };
    i128 w[26]; apply(0,w);
    long long lo=0,hi=1000000LL,k=hi;
    auto cond=[&](long long k){i128 w[26];apply(k,w);return w[cr]>=(i128)T;};
    if(!cond(hi)){cout<<"NOEXIT\n";return 0;}
    while(lo<=hi){long long mid=(lo+hi)/2; if(cond(mid)){k=mid;hi=mid-1;}else lo=mid+1;}
    i128 w2[26]; apply(k,w2);
    cout<<"k="<<k<<" out="<<(long long)w2[out]<<"\n";
    return 0;
}
