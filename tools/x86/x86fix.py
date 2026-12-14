import os
import re
import sys

KEEP_DATA = os.environ.get("X86_KEEP_DATA", "1") == "1"


DIRECTIVE = re.compile(r"[ \t]*#[ \t]*(\w+)")


def skip_else_branch(s, i):
    depth = 0
    while True:
        j = s.find("\n", i)
        if j < 0:
            return len(s)
        i = j + 1
        m = DIRECTIVE.match(s, i)
        if not m:
            continue
        d = m.group(1)
        if d in ("if", "ifdef", "ifndef"):
            depth += 1
        elif d == "endif":
            if depth == 0:
                return i
            depth -= 1


def skip_comment(s, i):
    if s.startswith("//", i):
        j = s.find("\n", i)
        return len(s) if j < 0 else j
    if s.startswith("/*", i):
        return s.index("*/", i + 2) + 2
    if i == 0 or s[i - 1] == "\n":
        m = DIRECTIVE.match(s, i)
        if m and m.group(1) in ("else", "elif"):
            return skip_else_branch(s, i)
        if m and m.group(1) in ("define", "undef", "include", "pragma", "error", "line"):
            j = i
            while True:
                j = s.find("\n", j)
                if j < 0:
                    return len(s)
                if s[j - 1] != "\\":
                    return j
                j += 1
    return i


def chunks(s):
    i, n, start = 0, len(s), 0
    depth = 0
    while i < n:
        j = skip_comment(s, i)
        if j != i:
            i = j
            continue
        c = s[i]
        if c == '"' or c == "'":
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == "\\" else 1
            i = j + 1
            continue
        if c in "([":
            depth += 1
        elif c in ")]":
            depth -= 1
        elif c == "{" and depth == 0:
            head = s[start:i]
            k, d = i, 0
            while True:
                j = skip_comment(s, k)
                if j != k:
                    k = j
                    continue
                if s[k] in "\"'":
                    q = s[k]
                    k += 1
                    while s[k] != q:
                        k += 2 if s[k] == "\\" else 1
                elif s[k] == "{":
                    d += 1
                elif s[k] == "}":
                    d -= 1
                    if d == 0:
                        break
                k += 1
            if "=" in head.split("(")[0] or re.search(r"=\s*$", head):
                e = s.index(";", k)
                yield ("init", head, s[start:e + 1])
                i = start = e + 1
                continue
            yield ("body", head, s[start:k + 1])
            i = start = k + 1
            continue
        elif c == ";" and depth == 0:
            yield ("decl", s[start:i + 1], s[start:i + 1])
            start = i + 1
        i += 1
    yield ("tail", s[start:], s[start:])

def as_extern(head):
    head = re.sub(r"//[^\n]*|/\*.*?\*/", "", head, flags=re.S)
    d = head.split("=", 1)[0].strip()
    d = re.sub(r"\bstatic\b", "", d).strip()
    d = re.sub(r"^extern\s+", "", d)
    return "extern " + d + ";"

def strip_attrs(s):
    out, i = [], 0
    while True:
        j = s.find("__attribute_x__", i)
        if j < 0:
            out.append(s[i:])
            return "".join(out)
        out.append(s[i:j])
        k = s.index("(", j)
        depth = 0
        while True:
            if s[k] == "(":
                depth += 1
            elif s[k] == ")":
                depth -= 1
                if depth == 0:
                    break
            k += 1
        i = k + 1


PACKED = re.compile(r"__attribute_x__\s*\(+\s*(__)?packed(__)?\s*\)+")


def wrap_packed(src):
    marks = [m.start() for m in PACKED.finditer(src)]
    if not marks:
        return src
    depth, d, starts = 0, [], [0]
    for i, c in enumerate(src):
        d.append(depth)
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                starts.append(i + 1)
        elif c == ";" and depth == 0:
            starts.append(i + 1)
    spans = []
    for p in marks:
        q = p
        if d[p] == 0:
            q = src.rfind("}", 0, p)
        while d[q] > 0 or src[q] != "{":
            q -= 1
        start = max(x for x in starts if x <= q)
        end = src.index(";", p)
        while d[end] != 0:
            end = src.index(";", end + 1)
        spans.append((start, end + 1))
    out, pos = [], 0
    for st, en in sorted(set(spans)):
        if st < pos:
            continue
        out.append(src[pos:st])
        out.append("\n#pragma pack(push, 1)\n" + src[st:en] + "\n#pragma pack(pop)\n")
        pos = en
    out.append(src[pos:])
    return "".join(out)


def case_ranges(src):
    def expand(m):
        lo, hi = int(m.group(1), 0), int(m.group(2), 0)
        return " ".join("case %d:" % v for v in range(lo, hi + 1))

    src = re.sub(r"case\s+(-?(?:0x[0-9A-Fa-f]+|\d+))\s*\.\.\.\s*(-?(?:0x[0-9A-Fa-f]+|\d+))\s*:", expand, src)
    return re.sub(r"(default\s*:)(\s*\})", r"\1 ;\2", src)


def main():
    sys.stdout.write(fix(sys.stdin.read()))


def split_top(body):
    parts, depth, cur = [], 0, ""
    for c in body:
        if c in "{(":
            depth += 1
        elif c in "})":
            depth -= 1
        if c == "," and depth == 0:
            parts.append(cur)
            cur = ""
        else:
            cur += c
    if cur.strip():
        parts.append(cur)
    return parts


def array_designators(src):
    changed = True
    while changed and re.search(r"[{,]\s*\[\s*(\d+|0x[0-9A-Fa-f]+)\s*\]\s*=", src):
        changed = False
        for m in re.finditer(r"\{", src):
            j = m.start()
            depth, k = 0, j
            while k < len(src):
                if src[k] == "{":
                    depth += 1
                elif src[k] == "}":
                    depth -= 1
                    if depth == 0:
                        break
                k += 1
            items = split_top(src[j + 1:k])
            if not items or not all(re.match(r"\s*\[\s*(\d+|0x[0-9A-Fa-f]+)\s*\]\s*=", it) for it in items):
                continue
            vals = {}
            for it in items:
                mm = re.match(r"\s*\[\s*(\d+|0x[0-9A-Fa-f]+)\s*\]\s*=\s*(.*)$", it, re.S)
                vals[int(mm.group(1), 0)] = mm.group(2).strip()
            zero = "{ 0 }" if any(v.startswith("{") for v in vals.values()) else "0"
            flat = ", ".join(vals.get(n, zero) for n in range(max(vals) + 1))
            src = src[: j + 1] + " " + flat + " " + src[k:]
            changed = True
            break
    return src


def global_protos():
    path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "build", "x86", "protos.txt")
    if not os.path.exists(path):
        return {}
    out = {}
    for l in open(path):
        name, proto = l.rstrip("\n").split("\t", 1)
        out[name] = proto
    return out


def add_missing_protos(src):
    protos = global_protos()
    if not protos:
        return src
    declared = set(re.findall(r"^[ \t]*(?!return\b)(?:extern\s+|static\s+)*[A-Za-z_][\w]*(?:\s+[\w]+)*[\s\*]+(\w+)\s*\([^;{()]*(?:\([^()]*\)[^;{()]*)*\)\s*[;{]", src, re.M))
    called = set(re.findall(r"\b(\w+)\s*\(", src))
    missing = [protos[n] for n in sorted(called - declared) if n in protos]
    if not missing:
        return src
    m = re.search(r"^[a-zA-Z_][\w \t\*]*\b\w+\s*\([^;{]*\)\s*\{", src, re.M)
    at = m.start() if m else len(src)
    return src[:at] + "\n".join(missing) + "\n" + src[at:]


def fix(src):
    src = re.sub(r"\{ \.(packed|raw) = ", "{ ", src)
    src = array_designators(src)
    src = case_ranges(strip_attrs(wrap_packed(src)))
    out, protos, first = [], [], None
    for kind, head, text in chunks(src):
        if kind == "init" and not KEEP_DATA:
            out.append("\n" + as_extern(head) + "\n")
        elif kind == "decl" and "=" in head and "(" not in head.split("=")[0] and not head.lstrip().startswith("typedef") and not KEEP_DATA:
            out.append("\n" + as_extern(head) + "\n")
        elif kind == "body" and re.search(r"\)\s*$", head) and not re.search(r"\b(struct|union|enum)\s+\w*\s*$", head):
            proto = re.sub(r"\s+", " ", head.strip())
            proto = re.sub(r"\bstatic\b ?", "", proto)
            protos.append(proto + ";")
            if first is None:
                first = len(out)
            out.append(text)
        else:
            out.append(text)
    if first is not None:
        out.insert(first, "\n" + "\n".join(protos) + "\n")
    return add_missing_protos("".join(out))


if __name__ == "__main__":
    main()
