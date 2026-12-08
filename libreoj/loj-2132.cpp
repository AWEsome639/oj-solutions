#include <cstdio>
#include <queue>
#include <vector>
#include <utility>
using namespace std;

typedef pair<long long, int> Node; /* (weight, depth) */

int main(){
    int n, k;
    if (scanf("%d %d", &n, &k) != 2) return 0;
    priority_queue<Node, vector<Node>, greater<Node> > pq;
    for (int i = 0; i < n; i++) {
        long long w;
        scanf("%lld", &w);
        pq.push(Node(w, 0));
    }
    if (n == 1) { printf("0\n0\n"); return 0; }
    if (k > 1) {
        int r = (n - 1) % (k - 1);
        int pad = (r == 0) ? 0 : (k - 1) - r;
        for (int i = 0; i < pad; i++) pq.push(Node(0, 0));
    }
    long long total = 0;
    int maxDepth = 0;
    while (pq.size() > 1) {
        long long sum = 0;
        int dep = 0;
        for (int i = 0; i < k && !pq.empty(); i++) {
            Node t = pq.top(); pq.pop();
            sum += t.first;
            if (t.second > dep) dep = t.second;
        }
        total += sum;
        maxDepth = dep + 1;
        pq.push(Node(sum, maxDepth));
    }
    printf("%lld\n%d\n", total, maxDepth);
    return 0;
}
