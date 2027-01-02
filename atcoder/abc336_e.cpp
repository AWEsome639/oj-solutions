#include <bits/stdc++.h>
using namespace std;
int main(){
    char buf[32]; if(scanf("%s",buf)!=1) return 0;
    string s=buf; int L=(int)s.size();
    long long ans=0;
    for(int S=1;S<=9*L;S++){
        // dp[pos][sum][rem][tight]
        vector<vector<vector<long long>>> cur(2, vector<vector<long long>>(S+1, vector<long long>(S,0)));
        cur[1][0][0]=1;
        for(int pos=0;pos<L;pos++){
            vector<vector<vector<long long>>> nx(2, vector<vector<long long>>(S+1, vector<long long>(S,0)));
            int lim=s[pos]-'0';
            for(int tight=0;tight<2;tight++) for(int sm=0;sm<=S;sm++) for(int r=0;r<S;r++){
                long long v=cur[tight][sm][r]; if(!v) continue;
                int up = tight ? lim : 9;
                for(int d=0;d<=up;d++){
                    int nsm=sm+d; if(nsm>S) break;
                    int nt = tight && (d==up) ? 1 : 0;
                    if(tight && d<up) nt=0;
                    int nr=(int)(((long long)r*10+d)%S);
                    nx[nt][nsm][nr]+=v;
                }
            }
            cur.swap(nx);
        }
        ans += cur[0][S][0]+cur[1][S][0];
    }
    printf("%lld\n",ans);
    return 0;
}
