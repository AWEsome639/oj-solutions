#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <unordered_map>
using namespace std;
static string gline(){
    string s; if(!getline(cin,s)) return string(); return s;
}
static vector<string> tokSplit(const string &s, const char *delim){
    vector<string> out; string cur;
    for(size_t i=0;i<=s.size();i++){
        char ch = (i<s.size())? s[i] : '\0';
        bool isDel=false;
        if(ch=='\0') isDel=true;
        else for(const char *d=delim;*d;d++) if(ch==*d){ isDel=true; break; }
        if(isDel){ if(!cur.empty()){ out.push_back(cur); cur.clear(); } }
        else cur += ch;
    }
    return out;
}
int main(){
    string line;
    while(getline(cin,line)){ if(tokSplit(line," \t\r\n").size()>0) break; }
    vector<string> h1=tokSplit(line," \t\r\n");
    int k1=h1.size();
    getline(cin,line); int r1=atoi(line.c_str());
    vector<long long> t1((size_t)r1*k1);
    for(int i=0;i<r1;i++){
        getline(cin,line);
        const char *p=line.c_str();
        for(int j=0;j<k1;j++){ char *e; t1[(size_t)i*k1+j]=strtoll(p,&e,10); p=e; }
    }
    getline(cin,line);
    while(tokSplit(line," \t\r\n").empty() && getline(cin,line)) {}
    vector<string> h2=tokSplit(line," \t\r\n");
    int k2=h2.size();
    getline(cin,line); int r2=atoi(line.c_str());
    vector<long long> t2((size_t)r2*k2);
    for(int i=0;i<r2;i++){
        getline(cin,line);
        const char *p=line.c_str();
        for(int j=0;j<k2;j++){ char *e; t2[(size_t)i*k2+j]=strtoll(p,&e,10); p=e; }
    }
    getline(cin,line); int q=atoi(line.c_str());
    for(int qi=0;qi<q;qi++){
        string sline;
        do { sline=gline(); } while(sline.size() && tokSplit(sline," \t\r\n").empty());
        vector<string> stk=tokSplit(sline," \t\r\n");
        vector<string> sel;
        for(size_t i=1;i<stk.size();i++){
            if(stk[i]=="JOIN") break;
            vector<string> parts=tokSplit(stk[i],",");
            for(size_t j=0;j<parts.size();j++) if(!parts[j].empty()) sel.push_back(parts[j]);
        }
        string jline=gline();
        while(tokSplit(jline," \t\r\n").empty()) jline=gline();
        vector<string> jtk=tokSplit(jline," \t\r\n");
        string cond;
        for(size_t i=0;i<jtk.size();i++) if(jtk[i].find('=')!=string::npos) cond=jtk[i];
        size_t eq=cond.find('=');
        string ca=cond.substr(0,eq), cb=cond.substr(eq+1);
        int ia=-1, ib=-1;
        for(int i=0;i<k1;i++) if(h1[i]==ca) ia=i;
        for(int i=0;i<k2;i++) if(h2[i]==cb) ib=i;
        vector<int> outIdx, outFrom;
        for(size_t i=0;i<sel.size();i++){
            int f=-1, idx=-1;
            for(int j=0;j<k1;j++) if(h1[j]==sel[i]){ f=0; idx=j; }
            if(f<0) for(int j=0;j<k2;j++) if(h2[j]==sel[i]){ f=1; idx=j; }
            outIdx.push_back(idx); outFrom.push_back(f);
        }
        for(size_t i=0;i<sel.size();i++){ if(i) printf(" "); printf("%s", sel[i].c_str()); }
        printf("\n");
        if(ia>=0 && ib>=0){
            unordered_map<long long, vector<int>> idx2;
            idx2.reserve((size_t)r2*2+10);
            for(int j=0;j<r2;j++) idx2[t2[(size_t)j*k2+ib]].push_back(j);
            vector<long long> flat; vector<int> rown;
            size_t m=sel.size();
            for(int i=0;i<r1;i++){
                unordered_map<long long, vector<int>>::iterator it = idx2.find(t1[(size_t)i*k1+ia]);
                if(it==idx2.end()) continue;
                const vector<int> &lst=it->second;
                for(size_t k=0;k<lst.size();k++){
                    int j=lst[k];
                    for(size_t c=0;c<m;c++) flat.push_back(outFrom[c]==0? t1[(size_t)i*k1+outIdx[c]] : t2[(size_t)j*k2+outIdx[c]]);
                    rown.push_back(1);
                }
            }
            size_t total=rown.size();
            vector<size_t> order(total);
            for(size_t i=0;i<total;i++) order[i]=i;
            sort(order.begin(), order.end(), [&](size_t A, size_t B){
                for(size_t c=0;c<m;c++){
                    long long x=flat[A*m+c], y=flat[B*m+c];
                    if(x!=y) return x<y;
                }
                return false;
            });
            for(size_t i=0;i<total;i++){ size_t base=order[i]*m; for(size_t c=0;c<m;c++){ if(c) printf(" "); printf("%lld", flat[base+c]); } printf("\n"); }
        }
        printf("\n");
    }
    return 0;
}
