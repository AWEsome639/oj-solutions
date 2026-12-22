#include <bits/stdc++.h>
using namespace std;
int main(){const int LIM=30000000;vector<bool> comp(LIM+3,false);for(int i=2;(long long)i*i<=LIM+2;i++)if(!comp[i])for(long long j=(long long)i*i;j<=LIM+2;j+=i)comp[(size_t)j]=true;vector<pair<int,int> > tw;tw.reserve(100000);for(int p=2;p+2<=LIM+2;p++)if(!comp[p]&&!comp[p+2]){tw.push_back(make_pair(p,p+2));if(tw.size()>=100000)break;}
 int T;if(scanf("%d",&T)!=1)return 0;string out;out.reserve((size_t)T*20);char buf[32];while(T--){int N;scanf("%d",&N);int l=sprintf(buf,"%d %d\n",tw[N-1].first,tw[N-1].second);out.append(buf,l);}fwrite(out.data(),1,out.size(),stdout);return 0;}
