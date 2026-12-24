"""Build every complete EUR duel C unit independently as a Windows x64 object."""
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
from collections import Counter,defaultdict
import argparse,re,tempfile,os,subprocess,json


parser=argparse.ArgumentParser()
parser.add_argument("--host-exports",type=Path)
parser.add_argument("--closure",action="store_true")
parser.add_argument("--story-overlay",action="store_true",
    help="Include the resident story bank for map, room or academy probes")
parser.add_argument("--zig",default="build/tool/ziglang/zig")
parser.add_argument("--out",type=Path,default=Path("build/duel-audit"))
parser.add_argument("-j",type=int,default=4)
parser.add_argument("--report-only",action="store_true")
parser.add_argument("--sdk-support",action="append",default=[], help="Host unit requiring official SDK declarations before local shims")
parser.add_argument("--support",nargs="*",default=[])
parser.add_argument("--include",action="append",default=[])
parser.add_argument("--variant",type=Path,action="append",default=[])
parser.add_argument("--root",type=Path,default=Path("../src/overlay002"))
opts=parser.parse_args()
opts.support.extend(opts.sdk_support)
if len(set(opts.support))!=len(opts.support):
    parser.error("Duplicate support unit")
root=opts.root
if opts.story_overlay and root.name not in ('overlay011','overlay012','overlay013'):
    parser.error("Story overlay residency is only established for map, room and academy")
out=opts.out
out.mkdir(exist_ok=True,parents=True)
units=sorted(root.rglob("*.c"))
flags=[opts.zig,"cc","-target","x86_64-windows-gnu","-std=c11","-I.","-I../include",
       "-fno-strict-aliasing","-O0","-g0","-fno-sanitize=all","-fno-color-diagnostics",
       "-Wpointer-to-int-cast","-Wint-to-pointer-cast","-Wshorten-64-to-32"]
if root==Path("build/duel-abi"): flags.append("-I../src/overlay002")
flags[5:5]=["-I"+path for path in opts.include]
overlay_name=root.name if root.name.startswith("overlay") else "overlay002"
def stem(p): return out/str(p.relative_to(root)).replace("/","_")
def obj(p): return stem(p).with_suffix(".obj")
# A later variant may build on the earlier one. Compile each unit only once.
variant={}
for folder in opts.variant:
    for path in folder.glob("*.c"):
        original=root/path.name
        if not original.is_file(): raise ValueError(path)
        variant[original]=path
if variant:
    (out/'variants.tsv').write_text("original\tadapted\n"+"".join(f"{p}\t{v}\n" for p,v in sorted(variant.items())))
from audit_cache import Batch
opts.batch=Batch(opts)
def compile_unit(p):
    proc=opts.batch.compile(flags,variant.get(p,p),obj(p))
    stem(p).with_suffix(".log").write_text(str(proc.returncode)+"\n"+proc.stdout)
    return proc.returncode==0

if not opts.report_only:
    # Zig can suppress warnings on a cache hit. Isolate the cache per inventory.
    cache=tempfile.TemporaryDirectory(dir=out)
    os.environ["ZIG_GLOBAL_CACHE_DIR"]=str(Path(cache.name).resolve())
    assert len(set(map(obj,units)))==len(units)
    with ThreadPoolExecutor(max_workers=opts.j) as pool:
        for i,ok in enumerate(pool.map(compile_unit,units),1):
            if i%500==0: print(i,"/",len(units),flush=True)

# Include only compiled host implementations and original main units supplied by Make.
support={}
for i,src in enumerate(opts.support):
    target=out/f"support_{i}.obj"
    if not opts.report_only:
        cmd=flags.copy()
        if src in opts.sdk_support:
            cmd[5:5]=["-I../include","-I../libs/nitro/include","-I../libs/runtime/include"]
        subprocess.run(cmd+["-c",src,"-o",str(target)],check=True)
    support[str(target)]=src

def family(sym):
    if sym.startswith(("data_","gOv","sOv")): return "data"
    if sym.startswith("func_ov"+overlay_name[-3:]+"_"): return overlay_name
    if sym.startswith("func_ov"): return "other overlay"
    if sym.startswith("func_"): return "main"
    if sym.startswith(("NNS_","G2","G3","GX","MI","DC_","OS_","FS_","FX_","PAD_","SND_")): return "SDK"
    return "runtime/other"

def diagnostics(s):
    tags=set()
    if re.search(r"pointer-to-int|int-to-pointer|int-conversion|pointer-types|shorten-64|pointer-sign",s):
        tags.add("pointer/width")
    if re.search(r"without a prototype|implicit-function|conflicting types|static assertion|too (few|many) arguments|incompatible function",s):
        tags.add("ABI")
    if re.search(r"file not found|undeclared (function|identifier) '(?:G2|G3|MI|GX|OS_|NNS_|DC_|FX_)",s):
        tags.add("SDK/runtime")
    if re.search(r"undeclared .*'(?:data_|func_ov)",s): tags.add("overlay/data")
    if re.search(r"__asm|asm block|ARM instruction",s): tags.add("ARM")
    return sorted(tags or {"other"})

records={}
sources={}
objects={}
for p in units:
    status,diag=stem(p).with_suffix(".log").read_text().split("\n",1)
    name=str(p.relative_to(root))
    if status=="0": objects[str(obj(p))]=name
    src=re.sub(r"/\*.*?\*/|//[^\n]*","",variant.get(p,p).read_text(),flags=re.S)
    if status=="0": sources[name]=src
    flags_set=set()
    if re.search(r"\b0x0[4567][0-9a-f]{6}\b",src,re.I): flags_set.add("hardware literal")
    if re.search(r"\b0x02[0-9a-f]{6}\b",src,re.I): flags_set.add("DS RAM literal")
    if re.search(r"\b(?:asm|__asm__|__asm)\s*[(\{]",src): flags_set.add("inline asm")
    issues=[line for line in diag.splitlines() if "error:" in line or "warning:" in line]
    errors=[x for x in issues if "error:" in x]
    if status!="0" and (not errors or not any(re.search(r":\d+:\d+: (fatal )?error:",x) for x in errors)):
        raise RuntimeError(f"compiler failed without source diagnostic for {name}: {diag[:500]}")
    records[name]=dict(errors=sorted(set().union(*(diagnostics(x) for x in errors))),compiled=status=="0",tags=sorted(flags_set.union(*(diagnostics(x) for x in issues))),diagnostics=issues)
defs=defaultdict(set)
uses=defaultdict(set)
paths=list(objects)+list(support)
providers={**objects,**support}
for i in range(0,len(paths),200):
    rows=subprocess.check_output(["nm","-A","-g","-P",*paths[i:i+200]],text=True)
    for line in rows.splitlines():
        path,sym,kind,*_=line.split()
        if sym.startswith((".refptr.","__real@","__xmm@")): continue
        if kind=="U": uses[sym].add(providers[path[:-1]])
        elif kind in "TDRBCS": defs[sym].add(providers[path[:-1]])
        if kind=="T" and path[:-1] in objects: records[objects[path[:-1]]].setdefault("functions",[]).append(sym)
missing=sorted(uses.keys()-defs.keys(),key=lambda s:(-len(uses[s]),s))
dup={k:sorted(v) for k,v in defs.items() if len(v)>1}
for sym in missing:
    for unit in uses[sym]:
        if unit in records: records[unit].setdefault("imports",[]).append(sym)
asm={str(p.relative_to(root)):re.findall(r"\.global\s+(\w+)",p.read_text()) for p in root.rglob("*.s")}
asm_symbols={s for group in asm.values() for s in group}
provided={s:uses[s]&records.keys() for s in defs if defs[s]&set(opts.support) and uses[s]&records.keys()}
(out/"resolved.tsv").write_text("symbol\tconsumers\tproviders\tunits\n"+"".join(
    f"{s}\t{len(provided[s])}\t{','.join(sorted(defs[s]))}\t{','.join(sorted(provided[s]))}\n"
    for s in sorted(provided,key=lambda s:(-len(provided[s]),s))))
from duel_abi import check
summary=dict(abi_scan=check(sources,uses,out),support_symbols=len(provided),direct_consumers=len(set().union(*provided.values())),support=opts.support,units=len(units),objects=len(objects),functions=sum(len(v.get("functions",[])) for v in records.values()),
    no_diagnostics_or_literals=sum(v["compiled"] and not v["tags"] for v in records.values()),
    failed_by_tag=dict(Counter(t for v in records.values() if not v["compiled"] for t in v["errors"])),
    compiled_by_tag=dict(Counter(t for v in records.values() if v["compiled"] for t in v["tags"])),
    duplicate_symbols=len(dup),unresolved=dict(Counter(family(s) for s in missing)),
    asm_files=len(asm),asm_imports=len(set(missing)&asm_symbols),cpp_files=len(list(root.rglob("*.cpp"))))
(out/"units.json").write_text(json.dumps(records,indent=2,sort_keys=True))
(out/"imports.tsv").write_text("family\tsymbol\tconsumers\tunits\n"+"".join(
    f"{family(s)}\t{s}\t{len(uses[s])}\t{','.join(sorted(uses[s]))}\n" for s in missing))
(out/"inventory.json").write_text(json.dumps(dict(assembly=asm,duplicates=dup),indent=2))
# A real no-entry DLL link, without bypassing unresolved references.
if paths:
    link=[opts.zig,"lld-link","/dll","/noentry","/nodefaultlib","/opt:noref","/errorlimit:0","/out:"+str(out/"probe.dll"),*paths]
    result=subprocess.run(link,stderr=subprocess.STDOUT,stdout=subprocess.PIPE,text=True)
    (out/"link.log").write_text(result.stdout)
    if result.returncode and not re.search("undefined symbol:|duplicate symbol:",result.stdout):
        raise RuntimeError(result.stdout[:500])
    summary["link_exit"]=result.returncode
(out/"summary.json").write_text(json.dumps(summary,indent=2))
print(json.dumps(summary))
if opts.closure:
    import closure
    with tempfile.TemporaryDirectory(dir=out) as cc_cache:
        os.environ["ZIG_GLOBAL_CACHE_DIR"]=str(Path(cc_cache).resolve())
        closure.run(opts,flags,objects,support,defs,uses,records,sources,diagnostics)
opts.batch.report()
