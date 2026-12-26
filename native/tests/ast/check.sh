#!/usr/bin/env bash
# Run manually in native/. Writes only build/ast-review. No build target
# consumes the candidate text. The reference tables come from the port.
set -euo pipefail
out=build/ast-review
mkdir -p "$out"
llvm=${LLVM_ROOT:-/usr/lib64/rocm/llvm}
export LD_LIBRARY_PATH="$llvm/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
read -r -a flags <<<"$("$llvm/bin/llvm-config" --cxxflags)"
for tool in thunks inventory; do
    "$llvm/bin/clang++" "${flags[@]}" tests/ast/"$tool".cpp -L"$llvm/lib" -lclang-cpp -lLLVM -o "$out/$tool"
done
find ../src/overlay002 -name '*.c' | LC_ALL=C sort >"$out/units"
"$out/inventory" <"$out/units" >"$out/inventory.tsv" 2>"$out/diagnostics.log"
python3 -B tests/ast/review.py "$out"
