#include <bits/stdc++.h>
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    std::vector<std::vector<int>> A(N, std::vector<int>(M));
    for(int i=0;i<N;i++) for(int j=0;j<M;j++) scanf("%d",&A[i][j]);
    std::vector<int> ptr(N,0);
    std::vector<char> alive(M+1,1);
    std::vector<int> cnt(M+1,0);
    for(int i=0;i<N;i++) cnt[A[i][0]]++;
    int aliveCnt=M;
    int best = INT_MAX;
    while(aliveCnt>0){
        int mx=-1, who=-1;
        for(int s=1;s<=M;s++) if(alive[s] && cnt[s]>mx){ mx=cnt[s]; who=s; }
        best = std::min(best, mx);
        alive[who]=0; aliveCnt--;
        for(int i=0;i<N;i++){
            if(A[i][ptr[i]]==who){
                // advance to next alive sport
                while(ptr[i]<M && !alive[A[i][ptr[i]]]) ptr[i]++;
                if(ptr[i]<M) cnt[A[i][ptr[i]]]++;
            }
        }
        cnt[who]=0;
    }
    printf("%d\n", best);
    return 0;
}
