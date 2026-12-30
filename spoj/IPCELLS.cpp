#include <cstdio>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>
#include <cctype>
using namespace std;
map<string,string> expr;
map<string,long long> memo;
long long evalCell(const string& n);
long long valTok(const string& t){
  bool isName=false;
  for(size_t i=0;i<t.size();i++) if(isalpha((unsigned char)t[i])) { isName=true; break; }
  if(isName) return evalCell(t);
  return atoll(t.c_str());
}
long long evalExpr(const string& s){
  vector<string> tk; string cur;
  for(size_t i=0;i<s.size();i++){
    char c=s[i];
    if(c=='+'||c=='-'||c=='*'||c=='/'||c==' '){ if(!cur.empty()){tk.push_back(cur);cur.clear();} if(c!=' ') tk.push_back(string(1,c)); }
    else cur.push_back(c);
  }
  if(!cur.empty()) tk.push_back(cur);
  long long total=0, sign=1; size_t i=0;
  while(i<tk.size()){
    if(tk[i]=="+"){sign=1;i++;continue;}
    if(tk[i]=="-"){sign=-1;i++;continue;}
    long long v=valTok(tk[i]); i++;
    while(i<tk.size()&&(tk[i]=="*"||tk[i]=="/")){
      char op=tk[i][0]; i++;
      long long w=valTok(tk[i]); i++;
      if(op=='*') v=v*w; else v=v/w;
    }
    total += sign*v; sign=1;
  }
  return total;
}
long long evalCell(const string& n){
  map<string,long long>::iterator it=memo.find(n);
  if(it!=memo.end()) return it->second;
  long long v=evalExpr(expr[n]);
  memo[n]=v; return v;
}
int main(){
  int T; if(scanf("%d",&T)!=1) return 0;
  string line;
  getline(cin,line);
  for(int tc=0;tc<T;tc++){
    expr.clear(); memo.clear();
    int N=-1;
    while(getline(cin,line)){
      if(line.find_first_not_of(" \t\r\n")==string::npos) continue;
      N=atoi(line.c_str()); break;
    }
    if(N<0) break;
    for(int i=0;i<N;i++){
      getline(cin,line);
      while(line.find_first_not_of(" \t\r\n")==string::npos) getline(cin,line);
      size_t eq=line.find('=');
      string nm=line.substr(0,eq);
      string ex=line.substr(eq+1);
      while(!nm.empty()&&(nm[nm.size()-1]==' '||nm[nm.size()-1]=='\t')) nm.erase(nm.size()-1);
      size_t st=nm.find_last_of(" \t");
      if(st!=string::npos) nm=nm.substr(st+1);
      expr[nm]=ex;
    }
    vector<string> rows;
    for(map<string,string>::iterator it=expr.begin();it!=expr.end();++it){
      char buf[64]; snprintf(buf,sizeof(buf),"%lld",evalCell(it->first));
      rows.push_back(it->first+" = "+buf);
    }
    sort(rows.begin(),rows.end());
    if(tc>0) printf("\n");
    for(size_t i=0;i<rows.size();i++) printf("%s\n",rows[i].c_str());
  }
  return 0;
}
