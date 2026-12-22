#include <bits/stdc++.h>
using namespace std;
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;vector<int> st(N+1,0),freq(Q+3,0),bit(Q+4,0);
 auto bitAdd=[&](int idx,int v){for(int i=idx+1;i<=Q+3;i+=i&-i)bit[i]+=v;};
 auto bitSum=[&](int cnt){int s=0,i=cnt;while(i>0){s+=bit[i];i-=i&-i;}return s;};
 freq[0]=N;bitAdd(0,N);int dec=0,minv=0;string out;out.reserve((size_t)Q*4);
 for(int qi=0;qi<Q;qi++){int t,x;scanf("%d %d",&t,&x);
  if(t==1){int old=st[x];freq[old]--;bitAdd(old,-1);st[x]=old+1;freq[st[x]]++;bitAdd(st[x],1);while(minv<=Q&&freq[minv]==0)minv++;if(minv>dec)dec++;}
  else{long long thr=(long long)dec+x;long long ans;if(thr>Q)ans=0;else ans=(long long)N-bitSum((int)thr);out+=to_string(ans);out+='\n';}
 }
 fputs(out.c_str(),stdout);return 0;}
