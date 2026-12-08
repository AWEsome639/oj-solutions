// LibreOJ #3542 -- "CSP-S 2021" Jet Bridge Allocation
// displayId = 3542, API id = 41440.  fileIo: airport.in / airport.out.
// checker = integers, 1000 ms, 512 MiB, no subtasks.
//
// ---------------------------------------------------------------------------
// 0. Problem (short form; full statement in loj3542_statement.md)
//
//   There are n jet bridges.  They are split into a domestic group and an
//   international group; domestic planes may only use domestic bridges and
//   international planes only international ones.  The rule is strictly
//   "first come, first served": when a plane arrives, if its zone still has
//   an idle bridge, the plane MUST park at a bridge (there is no option to
//   send it to the remote apron to save the bridge), otherwise it goes to
//   the remote apron.  Choose how many bridges each zone gets so that the
//   total number of planes parking at a bridge is maximized.
//
//   Guarantees: 1 <= n <= 1e5, m1,m2 >= 1, m1+m2 <= 1e5, all arrival and
//   departure times are DISTINCT positive integers <= 1e8, and a_i < b_i.
//
// ---------------------------------------------------------------------------
// 1. Reduction
//
//   The two zones are completely independent: a plane of one zone never uses
//   a bridge of the other zone.  So if k bridges are given to the domestic
//   zone and n-k to the international zone, the total is
//       F1(k) + F2(n-k),
//   where Fj(k) = number of zone-j planes served when zone j has k bridges.
//   Answer = max over k = 0..n.  It remains to compute Fj(k) for ALL k
//   efficiently (a separate O(mj) simulation per k would be O(n*mj)).
//
// ---------------------------------------------------------------------------
// 2. Key lemma (coupling): simulation with the SMALLEST free label
//
//   Give the n bridges of one zone the labels 1..n.  Simulate the zone with
//   the forced rule, and whenever several bridges are idle, use the one with
//   the SMALLEST label.  Let cnt[g] be the number of planes that used bridge
//   g, and let f(k) = cnt[1] + cnt[2] + ... + cnt[k].
//
//   Lemma: f(k) equals the number of planes served when this zone has exactly
//   k bridges.
//
//   Proof.  Let P(k) be the process with k bridges, labels 1..k, same rule.
//   Compare P(k) and P(k+1) event by event.  Claim: the state of bridges
//   1..k (which plane is parked there, and until when) is identical in both
//   processes at every moment.
//     - Initially both have bridges 1..k idle.
//     - A plane arrives at time t.  In both processes the same set of
//       bridges among 1..k become idle (departure <= t), so the smallest idle
//       label among 1..k is the same value g in both, unless all of 1..k are
//       busy.  In the first case P(k) and P(k+1) both park the plane at g
//       (it is the smallest idle label overall in P(k+1) too, because it is
//       smaller than k+1), so the state stays identical.  In the second case
//       P(k) sends the plane away and P(k+1) uses bridge k+1, which does not
//       touch bridges 1..k; the state on 1..k stays identical.
//   By induction the state on bridges 1..k of P(n) is always that of P(k).
//   Planes counted in f(k) are exactly the planes parked on bridges 1..k of
//   P(n), hence exactly the planes served by P(k).  QED.
//
//   (This is why "smallest free label" is required: an arbitrary choice of
//   the idle bridge breaks the prefix identity.  See the negative control in
//   the local tests: assigning the LARGEST idle label over-counts.)
//
// ---------------------------------------------------------------------------
// 3. Implementation
//
//   For one zone: sort flights by arrival time.  Keep
//     - a min-heap "idle" of labels of idle bridges (initial 1..n),
//     - a min-heap "busy" of (departure time, label).
//   For every flight in arrival order: release every busy bridge with
//   departure <= arrival into "idle"; if "idle" is non-empty, pop the smallest
//   label g, do ++cnt[g], and push (departure, g) into "busy"; otherwise the
//   plane goes to the remote apron and is not counted.
//   Then prefix-sum cnt[] to get f(0..n).
//
//   Note: all times are distinct, so "departure <= arrival" and
//   "departure < arrival" agree on the official data; we use <= because a
//   bridge is free from the departure instant on.
//
//   Complexity: O((m1+m2) log(n + m1 + m2)) time, O(n + m1 + m2) memory.
//
// ---------------------------------------------------------------------------
// 4. Edge cases checked
//
//   - k = 0 and k = n are both enumerated (one zone can get no bridge).
//   - n larger than the number of flights of both zones: extra bridges are
//     pushed but never popped; harmless.
//   - m1,m2 >= 1 by the statement, but the code also works if one side is 0.
//   - The answer is at most m1+m2 <= 1e5, int is enough; long long is used
//     anyway.
//   - No clamping, no floating point, no shifts by >= 32, no modular inverse.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
#include <functional>
#include <utility>

namespace {

const int MAXN = 100000;

int n;
int cntDom[MAXN + 2];
int cntInt[MAXN + 2];
int prefDom[MAXN + 2];
int prefInt[MAXN + 2];

// flights must be sorted by arrival time (then by departure time).
void simulate(std::vector<std::pair<int, int> >& flights, int* cnt) {
    // labels of idle bridges, always take the smallest one
    std::priority_queue<int, std::vector<int>, std::greater<int> > idle;
    for (int g = 1; g <= n; ++g) idle.push(g);

    // (departure time, bridge label), smallest departure on top
    std::priority_queue<std::pair<int, int>,
                        std::vector<std::pair<int, int> >,
                        std::greater<std::pair<int, int> > > busy;

    for (size_t i = 0; i < flights.size(); ++i) {
        int arr = flights[i].first;
        int dep = flights[i].second;

        // bridges whose plane left at or before "arr" are idle again
        while (!busy.empty() && busy.top().first <= arr) {
            idle.push(busy.top().second);
            busy.pop();
        }

        if (idle.empty()) continue;  // forced to the remote apron

        int g = idle.top();
        idle.pop();
        ++cnt[g];
        busy.push(std::make_pair(dep, g));
    }
}

}  // namespace

int main() {
    // fileIo per judgeInfo: airport.in / airport.out (keep both lines!)
    if (freopen("airport.in", "r", stdin) == NULL) return 0;
    if (freopen("airport.out", "w", stdout) == NULL) return 0;

    int m1 = 0, m2 = 0;
    if (scanf("%d %d %d", &n, &m1, &m2) != 3) return 0;

    std::vector<std::pair<int, int> > dom(m1), intl(m2);
    for (int i = 0; i < m1; ++i) scanf("%d %d", &dom[i].first, &dom[i].second);
    for (int i = 0; i < m2; ++i) scanf("%d %d", &intl[i].first, &intl[i].second);

    std::sort(dom.begin(), dom.end());
    std::sort(intl.begin(), intl.end());

    simulate(dom, cntDom);
    simulate(intl, cntInt);

    prefDom[0] = 0;
    prefInt[0] = 0;
    for (int k = 1; k <= n; ++k) {
        prefDom[k] = prefDom[k - 1] + cntDom[k];
        prefInt[k] = prefInt[k - 1] + cntInt[k];
    }

    long long best = 0;
    for (int k = 0; k <= n; ++k) {
        long long cur = (long long)prefDom[k] + (long long)prefInt[n - k];
        if (cur > best) best = cur;
    }

    printf("%lld\n", best);
    return 0;
}
