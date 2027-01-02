#include <cstdio>
#include <vector>
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    std::vector<int> R(N), H(N);
    std::vector<int> cntR(100002,0);
    std::vector<std::vector<int> > cnt(100002, std::vector<int>(4,0));
    for(int i=0;i<N;i++){ scanf("%d %d",&R[i],&H[i]); cntR[R[i]]++; cnt[R[i]][H[i]]++; }
    std::vector<long long> less(100002,0);
    for(int r=1;r<=100001;r++) less[r]=less[r-1]+cntR[r-1];
    long long total=N;
    for(int i=0;i<N;i++){
        int r=R[i], h=H[i];
        int beat = (h==1?2:(h==2?3:1));
        int loseTo = (h==2?1:(h==3?2:1));
        if(h==1) loseTo=3; else if(h==2) loseTo=1; else loseTo=2;
        long long win = less[r] + cnt[r][beat];
        long long los = (total - less[r] - cntR[r]) + cnt[r][loseTo];
        long long dra = cnt[r][h] - 1;
        printf("%lld %lld %lld\n", win, los, dra);
    }
    return 0;
}
