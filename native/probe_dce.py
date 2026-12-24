"""Apply LLVM global dead code elimination to a standalone test (main is the root)."""
import ctypes as c
import sys

llvm = c.CDLL("libLLVM-22.so")
ptr = c.c_void_p
string = c.c_char_p
out = c.POINTER(ptr)
err = c.POINTER(string)

def bind(name, result, *args):
    fn = getattr(llvm, 'LLVM'+name)
    fn.restype, fn.argtypes = result, args
    return fn

def checked(fn, *args):
    message = string()
    if fn(*args, c.byref(message)):
        raise SystemExit(message.value)

def read_module(path):
    buf, result = ptr(), ptr()
    checked(bind('CreateMemoryBufferWithContentsOfFile', c.c_int, string, out, err),
            path.encode(), c.byref(buf))
    checked(bind('ParseIRInContext', c.c_int, ptr, ptr, out, err),
            bind('GetGlobalContext', ptr)(), buf, c.byref(result))
    return result
module=read_module(sys.argv[1])
for arg in sys.argv[3:]:
    if arg.startswith('--link='):
        other=read_module(arg.split('=',1)[1])
        target_name=bind('GetTarget',string,ptr)
        if target_name(other)!=target_name(module): raise ValueError('target mismatch')
        if bind('LinkModules2',c.c_int,ptr,ptr)(module,other):
            raise SystemExit('IR link failed')
name = bind('GetValueName2', string, ptr, out)
linkage = bind('SetLinkage', None, ptr, c.c_int)
decl = bind('IsDeclaration', c.c_int, ptr)
fn = bind('GetFirstFunction', ptr, ptr)(module)
next_fn = bind('GetNextFunction', ptr, ptr)
roots={s.encode() for s in sys.argv[3:] if not s.startswith("--link=")} or {b'main'}
while fn:
    if not decl(fn) and name(fn, c.byref(ptr())) not in roots:
        linkage(fn, 8)  # LLVMInternalLinkage
    fn = next_fn(fn)
options = bind('CreatePassBuilderOptions', ptr)()
error = bind('RunPasses', ptr, ptr, string, ptr, ptr)(module, (b'default<O3>,globaldce,verify' if len(sys.argv)>3 else b'globaldce,verify'), None, options)
if error:
    raise SystemExit(bind('GetErrorMessage', string, ptr)(error))
for part in ('TargetInfo', 'Target', 'TargetMC', 'AsmPrinter', 'AsmParser'):
    bind('InitializeX86'+part, None)()
target = ptr()
triple = bind('GetTarget', string, ptr)(module)
checked(bind('GetTargetFromTriple', c.c_int, string, out, err), triple, c.byref(target))
machine = bind('CreateTargetMachine', ptr, ptr, string, string, string,
               c.c_int, c.c_int, c.c_int)(target, triple, b'x86-64', b'', 2, 2 if b'linux' in triple else 0, 0)
if not machine:
    raise SystemExit('No x64 target machine')
checked(bind('TargetMachineEmitToFile', c.c_int, ptr, ptr, string, c.c_int, err),
        machine, module, sys.argv[2].encode(), 1)
