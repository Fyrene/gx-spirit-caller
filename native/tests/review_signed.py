"""Make implicit int-to-unsigned comparison conversions explicit in audit copies."""
import json
import os
import shlex
import subprocess as sp


def typename(node):
    t = node.get('type', {})
    return t.get('desugaredQualType', t.get('qualType'))


def edits(node):
    if node.get('kind') == 'BinaryOperator' and node.get('opcode') in ('==','!=','<','>','<=','>='):
        operands = node['inner']
        if len(operands)==2 and all(typename(arg)=='unsigned int' for arg in operands):
            for arg in operands:
                if (arg.get('kind')!='ImplicitCastExpr' or arg.get('castKind')!='IntegralCast'
                        or len(arg.get('inner',[]))!=1 or typename(arg['inner'][0])!='int'):
                    continue
                start, end = arg['range']['begin'], arg['range']['end']
                if any('offset' not in p or 'includedFrom' in p for p in (start,end)):
                    continue
                yield start['offset'], end['offset']+end['tokLen']
    for child in node.get('inner', []):
        yield from edits(child)


def rewrite(name, path, candidate, include, flags, begin, end):
    raw = candidate.encode()
    path.write_bytes(raw)
    cmd = shlex.split(os.environ['WINCC']) + ['-iquote',str(include)] + flags + [
        '-Xclang','-ast-dump=json','-Xclang','-ast-dump-filter='+name,'-fsyntax-only',str(path)]
    proc = sp.run(cmd, stdout=sp.PIPE, stderr=sp.PIPE)
    path.with_suffix('.diagnostics').write_bytes(proc.stderr)
    errors = [line for line in proc.stderr.splitlines() if b'error:' in line]
    if proc.returncode != 1 or not errors or any(b'-Wsign-compare]' not in line for line in errors):
        return None
    decoder = json.JSONDecoder()
    trees = []
    rest = proc.stdout.decode().lstrip()
    while rest:
        tree, length = decoder.raw_decode(rest)
        rest = rest[length:].lstrip()
        if tree.get('kind')=='FunctionDecl' and tree.get('name')==name and any(
                n['kind']=='CompoundStmt' for n in tree.get('inner',[])):
            trees.append(tree)
    if len(trees)!=1:
        return None
    ranges = sorted(edits(trees[0]),reverse=True)
    if len(ranges)!=len(errors):
        return None
    for lo, hi in ranges:
        if not begin <= lo < hi <= end:
            return None
        raw = raw[:lo]+b'((unsigned int)('+raw[lo:hi]+b'))'+raw[hi:]
        end = lo
    return raw.decode()
