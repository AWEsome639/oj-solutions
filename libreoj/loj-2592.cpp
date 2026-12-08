// LOJ 2592 NOIP2010 Machine Translation   (displayId = 2592, API id = 2592)
//
// MODEL
// -----
// Memory is a FIFO queue of distinct words:
//   * hit  -> nothing changes; in particular a hit does NOT refresh the word,
//             so eviction order is insertion order, not last-use order;
//   * miss -> one dictionary lookup; if the queue is full (size == M), drop the
//             word that entered memory EARLIEST, then append the new word.
//
// CORRECTNESS (induction on the processed prefix of the article)
// --------------------------------------------------------------
// Invariant I_k: after the first k words, the queue holds exactly the words in
// memory, listed in the order they entered memory, and all entries are distinct.
// Base k = 0: statement says memory starts empty; queue is empty.
// Step, for the (k+1)-th word w:
//   * w in memory: the software finds it there and memory does not change; we
//     also change nothing. Distinctness is untouched.
//   * w not in memory: the software stores w into a free cell if fewer than M
//     words are present, otherwise it clears the earliest-entered word and puts
//     w into that cell. By I_k the queue front is exactly that earliest-entered
//     word, so "pop front iff size == M, then push w" reproduces memory exactly.
//     The pushed word was absent, so distinctness still holds.
// Hence each miss is one lookup and the count equals what the problem asks for.
//
// WHY NOT LRU: refreshing a word on a hit would evict by recency. Counterexample
// M=3, words 1 2 3 1 4 2: FIFO evicts 1 when 4 arrives (1 entered first), and
// the last 2 is a hit -> 4 lookups. LRU moves 1 to the back on the hit, evicts 2
// when 4 arrives, and the last 2 is a miss -> 5 lookups.
//
// EDGE CASES
// ----------
// * Words are NON-NEGATIVE, so 0 is a legal word: presence is a bool array, not
//   "last position > 0" (which would report the first word 0 as absent forever).
// * M = 1: every word different from the immediately previous one is a miss.
// * Consecutive duplicates are hits; nothing is evicted on a hit.
// * Words are at most 1000, hence a presence array of size 1001.
//
// COMPLEXITY: O(N) time, O(M + 1001) memory.

#include <cstdio>
#include <queue>

int main() {
    int M = 0, N = 0;
    if (std::scanf("%d %d", &M, &N) != 2) return 0;

    bool inMemory[1001] = {false};  // word values lie in [0, 1000]
    std::queue<int> memory;         // front = earliest inserted word
    int lookups = 0;

    for (int i = 0; i < N; ++i) {
        int w = 0;
        if (std::scanf("%d", &w) != 1) return 0;
        if (inMemory[w]) continue;  // in memory: no lookup, no reordering

        ++lookups;                  // absent: consult the external dictionary
        if (static_cast<int>(memory.size()) == M) {
            inMemory[memory.front()] = false;  // evict the earliest-entered word
            memory.pop();
        }
        memory.push(w);
        inMemory[w] = true;
    }

    std::printf("%d\n", lookups);
    return 0;
}
