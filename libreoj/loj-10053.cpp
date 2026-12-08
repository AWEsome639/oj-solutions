// LibreOJ #10053 - "L Language" (HNOI 2004)
//
// PROBLEM
//   A dictionary D of n words (n <= 20, word length <= 10) is given, then m
//   articles (m <= 20, article length <= 1 MB). For every article print the
//   length of its longest prefix that can be split into dictionary words.
//
// ALGORITHM: trie + reachability DP
//   Insert every word into a trie (at most 20*10+1 = 201 nodes).
//   For an article T of length L define
//       reach[i] <=> T[0..i) can be split into dictionary words.
//   reach[0] = 1 (empty prefix, zero words). Then for i = 0..L-1 with
//   reach[i], start at the trie root u = 0 and walk down T[i], T[i+1], ...;
//   whenever the current node is a terminal at depth d, the substring
//   T[i..i+d) is exactly a dictionary word, so set reach[i+d] = 1.
//   The answer is max{ i : reach[i] }.
//
// CORRECTNESS
//   (1) Soundness (reach implies splittable). reach[0] is the empty split.
//       Any reach[i] with i > 0 is produced from some reach[j], j < i, and a
//       trie hit that spells the dictionary word T[j..i). By induction on i,
//       T[0..j) has a valid split; appending that word gives a valid split
//       of T[0..i). Hence every reachable index is splittable.
//   (2) Completeness (splittable implies reach). Let T[0..i) have a valid
//       split w_1..w_k and let j be the boundary right before w_k. By
//       induction on k (or on j < i) reach[j] holds; w_k is a trie path of
//       length |w_k| from j ending in a terminal, so the walk started at j
//       sets reach[j + |w_k|] = reach[i]. Hence every splittable index is
//       reachable.
//   (3) The answer: (1) and (2) give reach[i] <=> prefix i is splittable,
//       therefore max{ i : reach[i] } is exactly the longest such prefix.
//
// COMPLEXITY
//   Building the trie is O(sum |word|) <= 200 node creations. For one
//   article the walk from each reachable position visits at most Lmax+1
//   nodes, where Lmax <= 10 is the longest word (a walk stops at the first
//   missing edge and the trie is never deeper than Lmax). So one article is
//   O(L * Lmax), and the whole input is O(sum |T| * Lmax) time and
//   O(L) bytes of DP state. There is no recursion, so no stack risk.
//
// EDGE CASES
//   * no non-empty understandable prefix -> prints 0
//   * the whole article is splittable     -> prints L
//   * a word longer than the article      -> the walk ends without a terminal
//   * duplicate words                     -> same terminal node, idempotent
//   * one word is a prefix of another     -> both nodes are terminals
//   * empty article (empty line)          -> L = 0 -> prints 0
//   * CR-LF line endings                  -> trailing '\r' is stripped
//
// INPUT / OUTPUT
//   stdin is read into one contiguous buffer (at most ~20 MB), words are
//   tokenized, then each article is taken as one line so that a 1 MB article
//   costs one pass. Answers are buffered and written once.

#include <cstdio>
#include <string>
#include <vector>

namespace {

const int ALPHABET = 26;
const int MAX_WORDS = 20;
const int MAX_WORD_LEN = 10;
const int MAX_NODES = MAX_WORDS * MAX_WORD_LEN + 1;

// child[0] is the trie root; node id 0 is never handed out as a child, so
// child[u][c] == 0 means "no such edge". All arrays are zero-initialized.
int child[MAX_NODES][ALPHABET];
unsigned char terminal[MAX_NODES];
int nodeCount = 0;

void trieInsert(const char* s, int len) {
    int u = 0;
    for (int i = 0; i < len; ++i) {
        int c = static_cast<unsigned char>(s[i]) - 'a';
        if (child[u][c] == 0) {
            ++nodeCount;
            child[u][c] = nodeCount;
        }
        u = child[u][c];
    }
    terminal[u] = 1;
}

std::string input;
std::size_t pos = 0;

void readAll() {
    char buf[1 << 16];
    std::size_t got;
    while ((got = std::fread(buf, 1, sizeof buf, stdin)) > 0) {
        input.append(buf, got);
    }
}

bool isBlank(char c) {
    return c == ' ' || c == '\n' || c == '\r' || c == '\t';
}

int readInt() {
    while (pos < input.size() && isBlank(input[pos])) ++pos;
    int v = 0;
    while (pos < input.size() && input[pos] >= '0' && input[pos] <= '9') {
        v = v * 10 + (input[pos] - '0');
        ++pos;
    }
    return v;
}

// Reads one whitespace-delimited token (a dictionary word).
void readToken(std::string& out) {
    while (pos < input.size() && isBlank(input[pos])) ++pos;
    out.clear();
    while (pos < input.size() && !isBlank(input[pos])) {
        out.push_back(input[pos]);
        ++pos;
    }
}

// Returns the length of the longest splittable prefix of t[0..len).
int solveArticle(const char* t, int len) {
    static std::vector<unsigned char> reach;
    reach.assign(static_cast<std::size_t>(len) + 1, 0);
    reach[0] = 1;
    int best = 0;
    for (int i = 0; i < len; ++i) {
        if (!reach[i]) continue;
        int u = 0;
        int j = i;
        while (j < len) {
            int c = static_cast<unsigned char>(t[j]) - 'a';
            if (c < 0 || c >= ALPHABET) break;  // defensive: data is 'a'..'z'
            u = child[u][c];
            if (u == 0) break;
            ++j;
            if (terminal[u]) {
                reach[j] = 1;
                if (j > best) best = j;
            }
        }
    }
    return best;
}

}  // namespace

int main() {
    readAll();

    int n = readInt();
    int m = readInt();

    std::string word;
    for (int i = 0; i < n; ++i) {
        readToken(word);
        trieInsert(word.c_str(), static_cast<int>(word.size()));
    }

    std::string out;
    out.reserve(static_cast<std::size_t>(m) * 8);

    for (int q = 0; q < m; ++q) {
        // Articles are whole lines. After the last word we are at the end of
        // its line, so consume exactly one line terminator first.
        while (pos < input.size() && input[pos] == '\r') ++pos;
        if (pos < input.size() && input[pos] == '\n') ++pos;

        std::size_t begin = pos;
        while (pos < input.size() && input[pos] != '\n') ++pos;
        std::size_t end = pos;
        if (end > begin && input[end - 1] == '\r') --end;

        int len = static_cast<int>(end - begin);
        int ans = solveArticle(input.data() + begin, len);

        char num[16];
        int written = std::snprintf(num, sizeof num, "%d\n", ans);
        out.append(num, static_cast<std::size_t>(written));
    }

    std::fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
