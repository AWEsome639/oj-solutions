#include <cstdio>
#include <cstdlib>
#include <unistd.h>
#include <sys/types.h>

static char bufA[1 << 16];
static char bufB[1 << 16];

static bool check_fd(int fd) {
    if (lseek(fd, 0, SEEK_SET) < 0) return false;
    // Skip the first line containing n.
    char ch;
    ssize_t r;
    while (true) {
        r = read(fd, &ch, 1);
        if (r <= 0) break;
        if (ch == '\n') break;
    }
    off_t pos = lseek(fd, 0, SEEK_CUR);
    off_t end = lseek(fd, 0, SEEK_END);
    if (pos < 0 || end < 0) return false;
    off_t L = pos, R = end - 1;
    // Skip leading whitespace.
    while (L <= R) {
        if (lseek(fd, L, SEEK_SET) < 0) return false;
        if (read(fd, &ch, 1) != 1) break;
        if (ch > ' ') break;
        ++L;
    }
    // Skip trailing whitespace.
    while (L <= R) {
        if (lseek(fd, R, SEEK_SET) < 0) return false;
        if (read(fd, &ch, 1) != 1) break;
        if (ch > ' ') break;
        --R;
    }
    const off_t B = (off_t)sizeof(bufA);
    while (L <= R) {
        off_t rem = R - L + 1;
        off_t len = rem < B ? rem : B;
        if (lseek(fd, L, SEEK_SET) < 0) return false;
        if (read(fd, bufA, (size_t)len) != (ssize_t)len) return false;
        if (lseek(fd, R - len + 1, SEEK_SET) < 0) return false;
        if (read(fd, bufB, (size_t)len) != (ssize_t)len) return false;
        for (off_t i = 0; i < len; ++i) {
            if (bufA[i] != bufB[len - 1 - i]) return false;
        }
        L += len;
        R -= len;
    }
    return true;
}

int main() {
    // Try the seekable stdin directly first (normal judge file redirection).
    off_t t = lseek(0, 0, SEEK_END);
    if (t >= 0) {
        bool ok = check_fd(0);
        fputs(ok ? "TAK\n" : "NIE\n", stdout);
        return 0;
    }
    // Non-seekable input (pipe): spool to an anonymous temporary file.
    FILE* tf = tmpfile();
    if (!tf) {
        // Last resort: fail gracefully.
        fputs("NIE\n", stdout);
        return 0;
    }
    int tfd = fileno(tf);
    char tmp[1 << 16];
    ssize_t r;
    while ((r = read(0, tmp, sizeof(tmp))) > 0) {
        ssize_t off = 0;
        while (off < r) {
            ssize_t w = write(tfd, tmp + off, (size_t)(r - off));
            if (w <= 0) break;
            off += w;
        }
    }
    bool ok = check_fd(tfd);
    fclose(tf);
    fputs(ok ? "TAK\n" : "NIE\n", stdout);
    return 0;
}
