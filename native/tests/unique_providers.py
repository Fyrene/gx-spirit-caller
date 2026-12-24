"""Reject duplicate public code or data before replacing a host archive."""
from collections import defaultdict
import subprocess
import sys

for archive in sys.argv[1:]:
    providers = defaultdict(list)
    output = subprocess.check_output(["nm","-A","-g","--defined-only",archive],text=True)
    for line in output.splitlines():
        parts = line.rsplit(None,2)
        if len(parts) != 3:
            continue
        owner, kind, symbol = parts
        if kind in {"T","D","B","R"} and not symbol.startswith(".refptr."):
            providers[symbol].append(owner)
    if not providers:
        raise SystemExit(f"No public definitions in {archive}")
    duplicates = {k:v for k,v in providers.items() if len(v)>1}
    if duplicates:
        raise SystemExit(f"Duplicate definitions in {archive}: {duplicates}")
    print(archive,len(providers),"unique public definitions")
