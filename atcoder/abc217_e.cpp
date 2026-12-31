#include <cstdio>
#include <deque>
#include <queue>
#include <functional>

int main() {
    int Q;
    if (scanf("%d", &Q) != 1) return 0;
    std::deque<int> dq;
    std::priority_queue<int, std::vector<int>, std::greater<int> > pq;
    while (Q--) {
        int c;
        scanf("%d", &c);
        if (c == 1) {
            int x;
            scanf("%d", &x);
            dq.push_back(x);
        } else if (c == 2) {
            if (!pq.empty()) {
                printf("%d\n", pq.top());
                pq.pop();
            } else {
                printf("%d\n", dq.front());
                dq.pop_front();
            }
        } else {
            while (!dq.empty()) {
                pq.push(dq.front());
                dq.pop_front();
            }
        }
    }
    return 0;
}
