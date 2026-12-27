#include <bits/stdc++.h>
using namespace std;
int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    const int MAXN=1000;
    vector<char> isPrime(MAXN+1,true);
    isPrime[0]=isPrime[1]=false;
    for(int i=2;i*i<=MAXN;i++) if(isPrime[i]) for(int j=i*i;j<=MAXN;j+=i) isPrime[j]=false;
    int n,x;
    while(cin>>n && n!=0){
        cin>>x;
        if(!(x>1 && x<n && isPrime[x])){
            cout << x << " is not a node!\n";
            continue;
        }
        vector<int> primes; vector<int> idx(n+1,-1);
        for(int p=2;p<n;p++) if(isPrime[p]){ idx[p]=(int)primes.size(); primes.push_back(p); }
        int k=primes.size();
        vector<vector<int>> adj(k);
        for(int i=0;i<k;i++){
            int p=primes[i];
            int q=n-p;
            if(q<=1) continue;
            int tmp=q;
            for(int d=2;(long long)d*d<=tmp;d++){
                while(tmp%d==0){
                    adj[i].push_back(idx[d]);
                    tmp/=d;
                }
            }
            if(tmp>1) adj[i].push_back(idx[tmp]);
        }
        vector<char> good(k,0);
        for(int i=0;i<k;i++){
            if(adj[i].size()==1){
                int v=adj[i][0];
                if(v==i) good[i]=1;
                else if(adj[v].size()==1 && adj[v][0]==i){ good[i]=1; good[v]=1; }
            }
        }
        int s=idx[x];
        vector<int> dist(k,-1);
        queue<int> q;
        dist[s]=0; q.push(s);
        int ans=-1;
        while(!q.empty()){
            int u=q.front(); q.pop();
            if(good[u]){ ans=dist[u]; break; }
            for(int v: adj[u]){
                if(dist[v]==-1){ dist[v]=dist[u]+1; q.push(v); }
            }
        }
        if(ans<0) cout << "Solution not reachable.\n";
        else cout << "Solution found at distance " << ans << ".\n";
    }
    return 0;
}
