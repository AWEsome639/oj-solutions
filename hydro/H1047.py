import sys

class Num:
    __slots__ = ('raw',)
    def __init__(self, raw):
        self.raw = raw

class Literal:
    __slots__ = ('name',)
    def __init__(self, name):
        self.name = name

UNDEF = Literal('undefined')
NULL = Literal('null')

class Parser:
    def __init__(self, s):
        self.s = s
        self.i = 0
        self.n = len(s)

    def skip_ws(self):
        s = self.s
        n = self.n
        i = self.i
        while i < n and s[i] in ' \t\r\n':
            i += 1
        self.i = i

    def parse_string(self):
        s = self.s
        n = self.n
        i = self.i
        # skip opening quote
        i += 1
        out = []
        while i < n:
            c = s[i]
            if c == '"':
                i += 1
                self.i = i
                return ''.join(out)
            if c == '\\':
                i += 1
                if i >= n:
                    break
                e = s[i]
                if e == '"':
                    out.append('"')
                    i += 1
                elif e == '\\':
                    out.append('\\')
                    i += 1
                elif e == '/':
                    out.append('/')
                    i += 1
                elif e == 'b':
                    out.append('\b')
                    i += 1
                elif e == 'f':
                    out.append('\f')
                    i += 1
                elif e == 'n':
                    out.append('\n')
                    i += 1
                elif e == 'r':
                    out.append('\r')
                    i += 1
                elif e == 't':
                    out.append('\t')
                    i += 1
                elif e == 'u':
                    if i + 4 < n:
                        hexs = s[i + 1:i + 5]
                        try:
                            cp = int(hexs, 16)
                            i += 5
                            # handle surrogate pair
                            if 0xD800 <= cp <= 0xDBFF and i + 5 < n and s[i] == '\\' and s[i + 1] == 'u':
                                lo = int(s[i + 2:i + 6], 16)
                                if 0xDC00 <= lo <= 0xDFFF:
                                    cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00)
                                    i += 6
                            out.append(chr(cp))
                        except Exception:
                            i += 1
                    else:
                        i += 1
                else:
                    out.append(e)
                    i += 1
            else:
                out.append(c)
                i += 1
        self.i = i
        return ''.join(out)

    def parse_value(self):
        self.skip_ws()
        s = self.s
        n = self.n
        i = self.i
        if i >= n:
            return UNDEF
        c = s[i]
        if c == '"':
            return self.parse_string()
        if c == '{':
            i += 1
            d = {}
            self.i = i
            self.skip_ws()
            if self.i < n and s[self.i] == '}':
                self.i += 1
                return d
            while True:
                self.skip_ws()
                if self.i < n and s[self.i] == '"':
                    key = self.parse_string()
                else:
                    # malformed; try to recover
                    key = ''
                self.skip_ws()
                if self.i < n and s[self.i] == ':':
                    self.i += 1
                val = self.parse_value()
                d[key] = val
                self.skip_ws()
                if self.i < n and s[self.i] == ',':
                    self.i += 1
                    continue
                if self.i < n and s[self.i] == '}':
                    self.i += 1
                break
            return d
        if c == '[':
            i += 1
            arr = []
            self.i = i
            self.skip_ws()
            if self.i < n and s[self.i] == ']':
                self.i += 1
                return arr
            while True:
                arr.append(self.parse_value())
                self.skip_ws()
                if self.i < n and s[self.i] == ',':
                    self.i += 1
                    continue
                if self.i < n and s[self.i] == ']':
                    self.i += 1
                break
            return arr
        # literal / number
        if s.startswith('true', i):
            self.i = i + 4
            return True
        if s.startswith('false', i):
            self.i = i + 5
            return False
        if s.startswith('null', i):
            self.i = i + 4
            return NULL
        if s.startswith('undefined', i):
            self.i = i + 9
            return UNDEF
        j = i
        if j < n and s[j] == '-':
            j += 1
        while j < n and (s[j].isdigit() or s[j] in '.eE+-'):
            j += 1
        raw = s[i:j]
        self.i = j
        return Num(raw)

def escape_string(v):
    out = ['"']
    for ch in v:
        o = ord(ch)
        if ch == '"':
            out.append('\\"')
        elif ch == '\\':
            out.append('\\\\')
        elif ch == '\b':
            out.append('\\b')
        elif ch == '\f':
            out.append('\\f')
        elif ch == '\n':
            out.append('\\n')
        elif ch == '\r':
            out.append('\\r')
        elif ch == '\t':
            out.append('\\t')
        elif o < 0x20:
            out.append('\\u%04x' % o)
        else:
            out.append(ch)
    out.append('"')
    return ''.join(out)

def serialize(v):
    if v is UNDEF:
        return 'undefined'
    if v is NULL:
        return 'null'
    if isinstance(v, bool):
        return 'true' if v else 'false'
    if isinstance(v, Num):
        return v.raw
    if isinstance(v, str):
        return escape_string(v)
    if isinstance(v, list):
        return '[Array]'
    if isinstance(v, dict):
        return '[Object]'
    return 'undefined'

def query(root, path):
    cur = root
    i = 0
    n = len(path)
    missing = False
    while i < n:
        c = path[i]
        if c == '.':
            i += 1
            continue
        if c == '[':
            j = path.find(']', i + 1)
            if j == -1:
                return UNDEF
            idxs = path[i + 1:j].strip()
            if idxs == '' or not idxs.isdigit():
                return UNDEF
            idx = int(idxs)
            i = j + 1
            if isinstance(cur, list):
                if 0 <= idx < len(cur):
                    cur = cur[idx]
                else:
                    return UNDEF
            elif isinstance(cur, str):
                if 0 <= idx < len(cur):
                    cur = cur[idx]
                else:
                    return UNDEF
            else:
                return UNDEF
        else:
            j = i
            while j < n and path[j] != '.' and path[j] != '[':
                j += 1
            key = path[i:j]
            i = j
            if isinstance(cur, dict) and key in cur:
                cur = cur[key]
            else:
                return UNDEF
    return cur

def main():
    data = sys.stdin.buffer.read().decode('utf-8', 'surrogateescape')
    # split into lines preserving order
    lines = data.splitlines()
    if not lines:
        return
    n = int(lines[0].strip())
    queries = []
    pos = 1
    while len(queries) < n and pos < len(lines):
        line = lines[pos].strip()
        pos += 1
        if line == '' and n > 0:
            # blank query line could be valid? skip only leading accidental blanks? keep as query ""
            queries.append('')
        else:
            queries.append(line)
    # find document: next non-empty line after queries? The document is line n+2 (1-indexed)
    # If blank lines were part of queries, our loop consumed them; document is at lines[pos] (possibly blank-skip)
    while pos < len(lines) and lines[pos].strip() == '':
        pos += 1
    doc = lines[pos] if pos < len(lines) else '{}'
    parser = Parser(doc)
    root = parser.parse_value()
    out = [serialize(query(root, q)) for q in queries]
    sys.stdout.write('\n'.join(out) + '\n')

if __name__ == '__main__':
    main()
