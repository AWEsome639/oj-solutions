// P1517 [ECNA 1988] 高精求小数幂：计算 R^n 的精确值（去前导 0、去小数末尾 0、整数不带小数点）
#include <bits/stdc++.h>
using namespace std;
typedef vector<int> Big;   // 小端 base 1e9
static Big mulBig(const Big&A, int v){
  Big r(A.size()+2, 0); long long carry=0;
  for(size_t i=0;i<A.size();i++){ long long cur=(long long)A[i]*v+carry; r[i]=cur%1000000000; carry=cur/1000000000; }
  size_t i=A.size();
  while(carry){ r[i++]=carry%1000000000; carry/=1000000000; }
  r.resize(i); while(r.size()>1 && r.back()==0) r.pop_back();
  return r;
}
static string toStr(const Big&A){
  string s=to_string(A.back());
  for(int i=(int)A.size()-2;i>=0;i--){ char buf[16]; snprintf(buf,sizeof(buf),"%09d",A[i]); s+=buf; }
  return s;
}
int main(){ string R; int n;
  while(cin>>R>>n){
    // 解析：去掉小数点
    string digits; int d=0; bool afterDot=false;
    for(char c:R){ if(c=='.'){ afterDot=true; continue; } digits+=c; if(afterDot) d++; }
    // 去前导 0
    size_t p=digits.find_first_not_of('0');
    if(p==string::npos){ printf("0\n"); continue; }
    digits=digits.substr(p);
    int v=0; for(char c:digits) v=v*10+(c-'0');
    Big res(1,1);
    for(int i=0;i<n;i++) res=mulBig(res, v);
    string s=toStr(res);
    int dec=d*n;
    // 补齐到至少 dec+1 位
    if((int)s.size()<=dec) s=string(dec+1-s.size(),'0')+s;
    string ip = s.substr(0, s.size()-dec);
    string fp = s.substr(s.size()-dec);
    // 去前导 0
    size_t q=ip.find_first_not_of('0');
    ip = (q==string::npos)? "" : ip.substr(q);
    // 去小数末尾 0
    while(!fp.empty() && fp.back()=='0') fp.pop_back();
    if(ip.empty()) printf(".%s\n", fp.c_str());
    else if(fp.empty()) printf("%s\n", ip.c_str());
    else printf("%s.%s\n", ip.c_str(), fp.c_str());
  }
  return 0; }
