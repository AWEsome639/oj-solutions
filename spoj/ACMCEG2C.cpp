#include <bits/stdc++.h>
using namespace std;
static char ibuf[1<<20];static size_t ip=0,il=0;
static int gc(){if(ip>=il){il=fread(ibuf,1,sizeof(ibuf),stdin);ip=0;if(il==0)return -1;}return ibuf[ip++];}
static bool readint(int &out){int c;do{c=gc();if(c==-1)return false;}while(c<=32);int sign=1;if(c=='-'){sign=-1;c=gc();}int v=0;while(c>32&&c!=-1){v=v*10+(c-'0');c=gc();}out=v*sign;return true;}
int main(){int t;if(!readint(t))return 0;string out;out.reserve(1<<20);char num[16];vector<int> arr;deque<int> dq;
 while(t--){int n,k;if(!readint(n))break;readint(k);arr.resize(n);for(int i=0;i<n;i++)readint(arr[i]);dq.clear();bool first=true;
  for(int i=0;i<n;i++){int v=arr[i];while(!dq.empty()&&arr[dq.back()]<=v)dq.pop_back();dq.push_back(i);if(dq.front()<=i-k)dq.pop_front();if(i>=k-1){if(!first)out+=' ';first=false;int x=arr[dq.front()];int l=sprintf(num,"%d",x);out.append(num,l);}}
  out+='\n';if(out.size()>(1u<<20)){fwrite(out.data(),1,out.size(),stdout);out.clear();}}
 if(!out.empty())fwrite(out.data(),1,out.size(),stdout);return 0;}
