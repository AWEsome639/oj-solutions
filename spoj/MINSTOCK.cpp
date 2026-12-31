#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <queue>
#include <unordered_map>
using namespace std;
static char rbuf[1<<16]; static int rpos=0, rlen=0;
static inline int gc(){
    if(rpos>=rlen){ rlen=(int)fread(rbuf,1,sizeof(rbuf),stdin); rpos=0; if(rlen<=0) return -1; }
    return (unsigned char)rbuf[rpos++];
}
static bool readWord(string &s){
    int c=gc();
    while(c!=-1 && (c==' '||c=='\n'||c=='\r'||c=='\t')) c=gc();
    if(c==-1) return false;
    s.clear();
    while(c!=-1 && c>' '){ s.push_back((char)c); c=gc(); }
    return true;
}
static inline long long readNum(){
    int c=gc(); while(c!=-1 && (c<'0'||c>'9')) c=gc();
    long long x=0; while(c>='0'&&c<='9'){ x=x*10+(c-'0'); c=gc(); }
    return x;
}
static char obuf[1<<16]; static int olen=0;
static inline void flush(){ if(olen){ fwrite(obuf,1,olen,stdout); olen=0; } }
static inline void opc(char c){ obuf[olen++]=c; if(olen>(1<<15)) flush(); }
static inline void olong(long long v){
    char t[24]; int k=0;
    if(v==0) t[k++]='0';
    while(v){ t[k++]=(char)('0'+v%10); v/=10; }
    while(k) opc(t[--k]);
}
int main(){
    long long n=readNum();
    if(n<=0) return 0;
    unordered_map<string,int> id;
    id.reserve(1<<21);
    vector<string> names;
    vector<long long> price;
    vector<char> bought;
    priority_queue<pair<long long,int>, vector<pair<long long,int> >, greater<pair<long long,int> > > pq;
    string tok, name;
    for(long long day=1; day<=n; day++){
        if(!readWord(tok)) break;
        if(tok=="1"){
            if(!readWord(name)) break;
            long long y=readNum();
            int idx;
            unordered_map<string,int>::iterator it=id.find(name);
            if(it==id.end()){
                idx=(int)names.size(); id[name]=idx; names.push_back(name);
                price.push_back(0); bought.push_back(0);
            } else idx=it->second;
            price[idx]=y; bought[idx]=0;
            pq.push(make_pair(y,idx));
        } else if(tok=="2"){
            if(!readWord(name)) break;
            long long z=readNum();
            unordered_map<string,int>::iterator it=id.find(name);
            if(it==id.end()) continue;
            int idx=it->second;
            price[idx]=z;
            pq.push(make_pair(z,idx));
        } else {
            readWord(name); /* consume "BUY" */
            while(!pq.empty()){
                pair<long long,int> t=pq.top();
                int idx=t.second;
                if(bought[idx] || price[idx]!=t.first){ pq.pop(); continue; }
                break;
            }
            if(pq.empty()) continue;
            pair<long long,int> t=pq.top(); pq.pop();
            int idx=t.second;
            bought[idx]=1;
            const string &nm=names[idx];
            for(size_t i=0;i<nm.size();i++) opc(nm[i]);
            opc(' '); olong(day); opc('\n');
        }
    }
    flush();
    return 0;
}
