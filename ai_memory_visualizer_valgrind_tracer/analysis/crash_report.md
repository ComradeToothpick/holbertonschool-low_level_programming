AI use disclosure:
AI was used to write this report, then I went over it and corrected any mistakes, then used AI to tidy up the formatting

# Crash Report: `crash_example`

| | |
|---|---|
| **Program** | `programs/crash_example.c` |
| **Tool** | Valgrind 3.26.0 (Memcheck), plus a native run |
| **Faulting instruction** | `0x400128A` in `main` |
| **Faulting address** | `0x0` |
| **Access** | 4-byte store (write of an `int`) |
| **Memory region involved** | None. The target is unmapped, and the bad pointer is held in `main`'s stack frame |

## 1. Description of the crash

`main` requests an array of `n = 0` integers, receives a NULL pointer, and then writes `42` through that pointer at `nums[0]`.

Observed behaviour:

1. `"crash_example: deterministic NULL dereference (segmentation fault)"` and `"requesting n=0"` are printed.
2. The statement `nums[0] = 42;` executes a 4-byte store to virtual address `0x0`.
3. The process is terminated by signal 11 (SIGSEGV).
4. The later `printf("nums[0]=%d")` and `free(nums)` never run.

Valgrind's report for the faulting access:

```
Invalid write of size 4
   at 0x400128A: main (crash_example)
 Address 0x0 is not stack'd, malloc'd or (recently) free'd

Process terminating with default action of signal 11 (SIGSEGV)
 Access not within mapped region at address 0x0
```

The example is deliberate: its first line announces a "deterministic NULL dereference". The analysis below treats it as a real defect so the fixes can be reused.

## 2. The invalid memory access

The access is the store `nums[0] = 42`. With `nums == NULL`, the address computed is `NULL + 0 * sizeof(int) = 0x0`.

**Stack, heap, or both?**

| Region | Involved? | Detail |
|---|---|---|
| **Stack** | Holds the bad pointer, but is not the target | `nums` and `n` are locals of `main`. Depending on optimisation, `nums` lives in a stack slot or a register. The frame of `allocate_numbers` (`n`, `arr`, `i`) was already popped before the fault. |
| **Heap** | Not involved | `malloc` was never called, because the guard in `allocate_numbers` returned before reaching it. Valgrind reports "not ... malloc'd". |
| **Target address `0x0`** | Neither | It is the unmapped first page of the address space. |

The only heap block in the process is a 1,024-byte stdout buffer allocated by `puts` inside libc. It is unrelated to the fault. It stays "still reachable" and is never freed, because the signal kills the process before exit handlers run.

## 3. Root cause analysis

### Direct cause

`main` uses the return value of `allocate_numbers(n)` without checking it. The function's `if (n <= 0) return NULL;` branch is taken for `n = 0`, so `nums` is set to NULL. No check sits between that assignment and the dereference.

### Contributing causes

| # | Cause | Where |
|---|---|---|
| 1 | The caller passes a degenerate size (`n = 0`) | `int n = 0;` in `main` |
| 2 | The callee overloads NULL to mean both "invalid argument" and "`malloc` failed". The caller cannot tell the two apart, and `main` handles neither. | `allocate_numbers` |
| 3 | `return NULL` on bad input moves the failure far from its origin. The fault shows up at the first use of `nums`, not at the call that produced the NULL. | `main` |

The same fault would occur if `n > 0` and `malloc` failed, since that path also returns NULL. With a valid `n` and a successful allocation, `nums[0] = 42` would be a valid write into a live heap block.

## 4. Why the memory access is invalid

- **At the language level:** a null pointer does not point to any object, so a dereference has no valid target. The C standard leaves the behaviour undefined, so the compiler and hardware are free to do anything.
- **At the machine level:**
  1. The store goes to virtual address `0x0`.
  2. The operating system deliberately leaves the lowest pages of every process unmapped (on Linux, controlled by `vm.mmap_min_addr`), so that NULL dereferences fail visibly instead of silently reading or writing real data.
  3. The CPU's address translation finds no mapping for that page and raises a page fault.
  4. The kernel finds no valid region at that address, so it delivers SIGSEGV to the process.
  5. With no handler installed, the default action terminates the process.
- **In Valgrind's terms:** address `0x0` is not inside any live heap block, stack, or recently freed block.

## 5. Suggested fix

> **Suggested fix.** These are proposals and have not been applied to the program. Because `crash_example` is a deliberate demonstration, apply them to a copy such as `crash_example_fixed.c`.

### Fix A (primary): check the return value before use

```c
nums = allocate_numbers(n);
if (nums == NULL)
{
    fprintf(stderr, "allocate_numbers(%d) failed\n", n);
    return 1;
}

nums[0] = 42;
```

This removes the invalid write. It handles both the `n <= 0` case and a real `malloc` failure.

### Fix B: validate the input where it originates

Reject or correct `n` before the call, for example by requiring `n > 0`, or by using a valid size such as `n = 5`. With a valid size and a successful `malloc`, `nums[0] = 42` is a valid write and `free(nums)` releases the block.

### Fix C (design): make failures distinguishable

Return a status code and pass the pointer back through an out-parameter. The caller can then handle invalid arguments and allocation failure separately.

```c
static int allocate_numbers(int n, int **out);
```

### Verification

Re-run each fix under `valgrind --leak-check=full`. Expected results, not yet verified:

- **Fix A with `n = 0`:** no invalid write and no SIGSEGV. The process exits normally with status 1, and the stdout buffer is freed at exit.
- **Fix B, or Fix A with `n = 5`:** `nums[0]` is written and printed, and `free(nums)` runs. Expect 0 errors and no leaks, with 2 allocs and 2 frees (the array and the stdout buffer).
