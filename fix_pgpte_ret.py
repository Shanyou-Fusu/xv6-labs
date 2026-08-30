#!/usr/bin/env python3
"""Fix sys_pgpte: return 0 (not ~0ULL) when PTE not found or not V.
This matches original expected value from pristine commit 8420035
(where superpg_free: OK previously passed). Also confirm the pgpte helper
in kernel/vm.c exists (it's just a walk wrapper, not strictly needed since
we call walk directly in sys_pgpte, but having it consistent doesn't hurt)."""
from pathlib import Path
SYSPROC = Path("/home/shanyoufusu/xv6-labs-2025/kernel/sysproc.c")
text = SYSPROC.read_text()

old = """      pte_t *pte = walk(p->pagetable, va, 0);
  if(pte == 0 || (*pte & PTE_V) == 0)
    return ~0ULL;
  return *pte;"""
new = """      pte_t *pte = walk(p->pagetable, va, 0);
  if(pte == 0 || (*pte & PTE_V) == 0)
    return 0;
  return *pte;"""

assert old in text, f"sys_pgpte ~0ULL block not found verbatim. Current: {repr(text[text.find('sys_pgpte'):text.find('sys_pgpte')+400])}"
SYSPROC.write_text(text.replace(old, new))
print("[OK] sys_pgpte return ~0ULL -> return 0 (invalid PTE returns 0).")
