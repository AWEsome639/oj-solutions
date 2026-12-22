#include <bits/stdc++.h>
using namespace std;
int main(){string out;out.reserve(1<<20);static char buf[1<<20];size_t p=0,l=0;auto gc=[&]()->int{if(p>=l){l=fread(buf,1,sizeof(buf),stdin);p=0;if(l==0)return -1;}return buf[p++];};
 while(true){int c;do{c=gc();if(c==-1){fwrite(out.data(),1,out.size(),stdout);return 0;}}while(c<=32);string s;while(c>32){s.push_back((char)c);c=gc();}if(s=="0"){fwrite(out.data(),1,out.size(),stdout);return 0;}unsigned long long val=0;int k=0;for(int i=(int)s.size()-1;i>=0;i--,k++){int d=s[i]-'0';if(d)val+=(unsigned long long)d*((1ULL<<(k+1))-1);}out+=to_string(val);out+='\n';if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}
 return 0;}
