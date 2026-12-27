# Lab: System Calls (MIT 6.1810, 2026)

[Lab handout](https://pdos.csail.mit.edu/6.1810/2026/labs/syscall.html)

## What's here
| Part | What I did | Main files |
|---|---|---|
| Using gdb | Traced a system call and a kernel page fault | `answers-syscall.txt` |
| Sandbox | Added `interpose(mask, path)` to block system calls | `kernel/syscall.c`, `sysproc.c`, `proc.c` |
| Attack | Recovered data left in freed pages | `user/attack.c` |

## Sandbox design
- Bit `n` of the mask blocks system call number `n`.
- A blocked `open` or `exec` is still allowed if the path matches exactly.
- Children inherit the mask and path through `fork`.
- Later calls can add restrictions but not remove them.

## What I learned: adding a system call

Using `interpose` as the example:

1. **`user/user.h`:** declare `int interpose(int, const char*);` so user code can call it.
2. **`user/usys.pl`:** add `entry("interpose");`. This generates the stub that puts the call number in `a7` and runs `ecall`.
3. **`kernel/syscall.h`:** define `SYS_interpose 23`, the number shared by user and kernel.
4. **`kernel/syscall.c`:** declare `sys_interpose` and add it to the `syscalls[]` table.
5. **`kernel/sysproc.c`:** implement it, reading arguments from the saved registers with `argint` and `argstr`.
6. **`kernel/proc.h` and `proc.c`:** add `mask` and `allowed_path` to `struct proc`, and copy them to the child in `kfork`.
7. **A user program** (`user/sandbox.c`): call it, and add the program to `UPROGS` in the `Makefile`.

The call path is: `interpose()` → stub → `ecall` → trampoline → `usertrap()` → `syscall()` → `sys_interpose()`. The return value goes back to the user in `a0`.

## Run it
    make qemu     # boot xv6
    make grade    # run the lab tests
