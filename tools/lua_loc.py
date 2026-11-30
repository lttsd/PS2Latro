import re

_TOK = re.compile(r'''\s+|--[^\n]*|"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|[A-Za-z_][A-Za-z_0-9]*|-?\d+(?:\.\d+)?|[{}=,\[\];]''')

def _unescape(s):
    return re.sub(r'\\(.)', lambda m: {"n": "\n", "t": "\t"}.get(m.group(1), m.group(1)), s)

def parse(src):
    toks = [m.group(0) for m in _TOK.finditer(src) if not m.group(0).isspace() and not m.group(0).startswith("--")]
    pos = 0

    def value():
        nonlocal pos
        t = toks[pos]
        if t == "{":
            pos += 1
            return table()
        pos += 1
        if t[0] in "\"'":
            return _unescape(t[1:-1])
        if t in ("true", "false"):
            return t == "true"
        if t == "nil":
            return None
        return float(t) if "." in t else int(t)

    def table():
        nonlocal pos
        d, n = {}, 0
        while toks[pos] != "}":
            if toks[pos] == "[":
                pos += 1
                k = value()
                pos += 2
                d[k] = value()
            elif toks[pos + 1] == "=":
                k = toks[pos]
                pos += 2
                d[k] = value()
            else:
                n += 1
                d[n] = value()
            if toks[pos] in (",", ";"):
                pos += 1
        pos += 1
        return d

    assert toks[0] == "return"
    pos = 1
    return value()
