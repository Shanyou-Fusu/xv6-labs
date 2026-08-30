#!/usr/bin/env python3
"""Fix unused variable 'ck' in kernel/vm.c uvmdealloc function."""
from pathlib import Path
FILE = Path("/home/shanyoufusu/xv6-labs-2025/kernel/vm.c")
text = FILE.read_text()

OLD = """    uvmunmap(pagetable, PGROUNDUP(newsz), npages, 1);
    pte_t *ck = walk(pagetable, PGROUNDUP(newsz), 0);
    printf("[DEBUG-UVMDEALLOC] after uvmunmap: pte_ptr=%p pte_val_after=%p\\n",
           (void*)ck, ck ? (void*)*ck : (void*)0);"""
NEW = """    uvmunmap(pagetable, PGROUNDUP(newsz), npages, 1);"""

assert OLD in text, "ck variable block not found verbatim"
text2 = text.replace(OLD, NEW)

# Also check if other debug printf remnants still exist (maybe the strip_debug missed the printf
# portion and we still have the args line). Confirm no more DEBUG- strings remain.
import re
assert "DEBUG-" not in text2, f"DEBUG- still in text2: {[m.group() for m in re.finditer(r'DEBUG-', text2)]}"

FILE.write_text(text2)
print("[OK] Removed unused 'ck' variable; no DEBUG- strings remain.")
