"""Conservative cross-object checks for explicit C signatures in overlay sources."""
import re

signature = re.compile(
    r"^\s*(?:extern\s+)?(?:[\w]+[ \t]+)+\**\s*(func_ov[0-9]{3}_[0-9a-f]{8})\s*"
    r"\(([^(){};]*)\)\s*([;{])", re.M)
scalar = re.compile(r"(?:(?:const|volatile|signed|unsigned)\s+)*(?:int|short|char|unsigned|signed|[us](?:8|16|32)|(?:u?int(?:8|16|32)_t))(?:\s+\w+)?$")

def arguments(params):
    params=params.strip()
    if not params or "..." in params:
        return None
    if params=="void":
        return []
    return ["pointer" if "*" in arg or "[" in arg else
            "scalar" if scalar.fullmatch(arg.strip()) else "unknown"
            for arg in params.split(",")]

def check(sources,uses,out,include_main=False,known_symbols=None):
    pattern=re.compile(signature.pattern.replace("func_ov[0-9]{3}_","func_(?:ov[0-9]{3}_)?"),signature.flags) if include_main else signature
    if known_symbols is not None:
        # Use only names identified as unique functions in this EUR index.
        pattern=re.compile(signature.pattern.replace("func_ov[0-9]{3}_[0-9a-f]{8}",r"[A-Za-z_]\w*"),signature.flags)
    definitions={}
    calls=[]
    for unit,src in sources.items():
        for match in pattern.finditer(src):
            name,params,end=match.groups()
            if known_symbols is not None and name not in known_symbols:
                continue
            args=arguments(params)
            if args is None:
                continue
            if include_main:
                ret=src[match.start():match.start(1)].strip().removeprefix("extern ").strip()
                args.insert(0,"pointer" if "*" in ret else "scalar" if scalar.fullmatch(ret) else "unknown")
            if end=="{":
                definitions[name]=(unit,args)
            elif unit in uses.get(name,()):
                calls.append((unit,name,args))
    rows=set()
    checked=set()
    for unit,name,args in calls:
        if name not in definitions:
            continue
        target,expected=definitions[name]
        checked.add((unit,name))
        if len(args)!=len(expected):
            rows.add((name,unit,target,"arity",str(len(args)-int(include_main)),str(len(expected)-int(include_main))))
        for i,(got,want) in enumerate(zip(args,expected),0 if include_main else 1):
            if got!=want and "unknown" not in (got,want):
                rows.add((name,unit,target,str(i) if i else "return",got,want))
    (out/"abi.tsv").write_text("symbol\tcaller\tprovider\targument\tdeclared\tdefined\n"+
        "".join("\t".join(row)+"\n" for row in sorted(rows)))
    return dict(checked_edges=len(checked),suspect_edges=len({r[:2] for r in rows}),
                suspect_symbols=len({r[0] for r in rows}))
