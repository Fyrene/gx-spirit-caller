"""Turn the two EUR BSS fragments into native COFF/ELF storage, never code."""
import re
from pathlib import Path

def generate():
    yield ".bss"
    seen=set()
    for src in sorted(Path("../src/overlay002/bss").glob("*.s")):
        lines=[s.split(";")[0].strip() for s in src.read_text().splitlines()]
        lines=[s for s in lines if s]
        assert lines.pop(0)==".bss" and not len(lines)%3
        yield ".balign 16"
        address=None
        for i in range(0,len(lines),3):
            export,label,space=lines[i:i+3]
            symbol=re.fullmatch(r"\.global (data_ov002_([0-9a-f]{8}))",export)
            assert symbol and label==symbol[1]+":" and label not in seen
            seen.add(label)
            start=int(symbol[2],16)
            assert address is None or start==address
            n=int(re.fullmatch(r"\.space (0x[0-9a-f]+)",space)[1],16)
            address=start+n
            yield ".globl "+symbol[1]
            yield label
            yield f".zero {n}"
    assert len(seen)==140
    yield '#ifndef _WIN32\n.section .note.GNU-stack,"",@progbits\n#endif'
Path("build/duel_storage.S").write_text("\n".join(generate())+"\n")
