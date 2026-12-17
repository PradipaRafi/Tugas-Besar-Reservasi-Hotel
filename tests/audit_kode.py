"""
Audit mandiri aturan Tubes Struktur Data (Topik 13 - Reservasi Kamar Hotel).

Memeriksa seluruh *.h dan *.cpp di root proyek:
  - #include hanya <iostream>, <string>, <iomanip>, <cstdlib>, <ctime>
  - tidak ada switch-case
  - tidak ada break / return di dalam blok for / while / do-while (komentar & string diabaikan)
  - tidak ada variabel global (pernyataan top-level selain struct/typedef/enum/using/fungsi)
  - setiap deklarasi & definisi fungsi diawali komentar yang memuat I.S. dan F.S.

Pemakaian:  python tests/audit_kode.py [folder_proyek]
"""
import re, sys, glob, os

ALLOWED = {"iostream", "string", "iomanip", "cstdlib", "ctime"}
root = sys.argv[1] if len(sys.argv) > 1 else os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
files = sorted(glob.glob(os.path.join(root, "*.h")) + glob.glob(os.path.join(root, "*.cpp")))
problems = 0

def strip(src):
    """Replace comments & string/char literals with spaces (keep newlines)."""
    out, i, n = [], 0, len(src)
    while i < n:
        c = src[i]
        if src.startswith("//", i):
            j = src.find("\n", i); j = n if j < 0 else j
            out.append(" " * (j - i)); i = j
        elif src.startswith("/*", i):
            j = src.find("*/", i) + 2
            out.append(re.sub(r"[^\n]", " ", src[i:j])); i = j
        elif c in "\"'":
            j = i + 1
            while src[j] != c:
                j += 2 if src[j] == "\\" else 1
            out.append(" " * (j + 1 - i)); i = j + 1
        else:
            out.append(c); i += 1
    return "".join(out)

def match_paren(s, i):
    depth = 0
    for j in range(i, len(s)):
        if s[j] == "(": depth += 1
        elif s[j] == ")":
            depth -= 1
            if depth == 0: return j
    return -1

for f in files:
    raw = open(f, encoding="utf-8").read()
    s = strip(raw)
    name = os.path.basename(f)
    line_of = lambda pos: s.count("\n", 0, pos) + 1

    # 1) includes
    for m in re.finditer(r'#include\s*<([^>]+)>', raw):
        if m.group(1) not in ALLOWED:
            print(f"[INCLUDE] {name}:{line_of(m.start())} <{m.group(1)}> tidak diizinkan"); problems += 1

    # 2) switch anywhere
    for m in re.finditer(r'\bswitch\b', s):
        print(f"[SWITCH] {name}:{line_of(m.start())}"); problems += 1

    # 3) break/return inside loops
    tokens = list(re.finditer(r'\b(for|while|do|break|return|continue|goto)\b|[{}();]', s))
    stack = []            # each entry: True if loop block
    pending_loop = False  # next '{' opens loop body
    single_stmt_loop = 0  # loop bodies without braces
    k = 0
    skip_until = -1
    while k < len(tokens):
        t = tokens[k]; tok = t.group(0); pos = t.start()
        if pos < skip_until:
            k += 1; continue
        in_loop = any(stack) or single_stmt_loop > 0
        if tok in ("for", "while"):
            p = s.find("(", t.end()); q = match_paren(s, p)
            nxt = s[q + 1:].lstrip()
            if tok == "while" and nxt.startswith(";"):
                pass  # tail of do-while
            elif nxt.startswith("{"):
                pending_loop = True
            else:
                print(f"[NO-BRACE-LOOP] {name}:{line_of(pos)}"); problems += 1
            skip_until = q + 1
        elif tok == "do":
            pending_loop = True
        elif tok == "{":
            stack.append(pending_loop); pending_loop = False
        elif tok == "}":
            stack.pop()
        elif tok in ("break", "return", "continue", "goto") and in_loop:
            if tok in ("break", "return"):
                print(f"[{tok.upper()}-IN-LOOP] {name}:{line_of(pos)}"); problems += 1
        k += 1

    # 4) globals & I.S./F.S. for every top-level function decl/def
    depth = 0
    lines = s.split("\n"); rawlines = raw.split("\n")
    stmt_start = None; buf = ""
    i = 0; idx = 0
    # walk chars tracking depth, collect top-level statements
    top_stmts = []
    cur = ""; cur_line = 1; line = 1
    for ch in s:
        if depth == 0:
            if cur.strip() == "": cur_line = line
            cur += ch
        if ch == "{":
            if depth == 0:
                top_stmts.append((cur_line, cur[:-1].strip(), "{")); cur = ""
            depth += 1
        elif ch == "}":
            depth -= 1
            if depth == 0: cur = ""
        elif ch == ";" and depth == 0:
            top_stmts.append((cur_line, cur[:-1].strip(), ";")); cur = ""
        if ch == "\n": line += 1
    for ln, text, end in top_stmts:
        t = " ".join(text.split())
        t = re.sub(r"^#\S+.*?(?=\b(?:struct|typedef|enum|using|[A-Za-z_]))", "", t) if t.startswith("#") else t
        t = "\n".join(x for x in text.split("\n") if not x.strip().startswith("#"))
        t = " ".join(t.split())
        if t == "" or t.startswith(("struct", "typedef", "enum", "using")):
            continue
        if "(" in t:
            # function declaration/definition: find the comment above it in raw source
            fn_line = ln
            # first non-empty, non-preprocessor raw line at/after ln
            j = fn_line - 1
            while j < len(lines) and (lines[j].strip() == "" or lines[j].strip().startswith("#")):
                j += 1
            above = "\n".join(rawlines[max(0, j - 8):j])
            last_comment_end = above.rfind("*/")
            ok = last_comment_end >= 0 and "I.S." in above and "F.S." in above \
                 and above[last_comment_end + 2:].strip() == ""
            if not ok:
                print(f"[NO-IS-FS] {name}:{j+1} {t[:70]}"); problems += 1
        else:
            print(f"[GLOBAL?] {name}:{ln} {t[:70]}"); problems += 1

    nfunc = sum(1 for ln, text, end in top_stmts if "(" in text and not " ".join(text.split()).startswith(("struct","typedef","enum","using")))
    print(f"  {name}: {nfunc} deklarasi/definisi fungsi diperiksa")

print("TOTAL MASALAH:", problems)
