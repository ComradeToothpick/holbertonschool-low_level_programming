AI use disclosure:
AI was used to conduct this analysis, which I then went over and corrected, then used AI to format the document

# Valgrind Report: ai_memory_visualizer_valgrind_tracer

Memcheck (Valgrind 3.26.0) results for the four example programs, with each warning mapped to a specific memory misuse.

Scope: no run reported use of uninitialised memory (no "uninitialised value" warnings).

Summary
Program Valgrind report Classification
crash_example   Invalid write of size 4, address 0x0    NULL pointer dereference (write)
    SIGSEGV termination Consequence of the write, not a second error
    1,024 bytes still reachable Not an error: stdout buffer allocated by puts, never freed
aliasing_example    Invalid read of size 4, 8 bytes inside freed block  Use-after-free (read)
    Invalid write of size 4, 12 bytes inside freed block    Use-after-free (write)
    Invalid read of size 4, 12 bytes inside freed block Use-after-free (read)
heap_example    6 bytes in 1 block definitely lost  Leak due to lost ownership
stack_example   0 errors    None
Heap totals
Program Allocs / frees  Bytes allocated Composition
crash_example   1 / 0   1,024   stdout buffer only
stack_example   1 / 1   1,024   stdout buffer only
aliasing_example    2 / 2   1,044   20 + 1,024 (stdout buffer)
heap_example    5 / 4   1,066   42 + 1,024 (stdout buffer)

1. crash_example

Command: valgrind --leak-check=full --show-leak-kinds=all ./crash_example

Issue 1.1: Invalid write of size 4 (NULL pointer dereference)
Valgrind message: Invalid write of size 4 at 0x400128A: main, Address 0x0 is not stack'd, malloc'd or (recently) free'd
Memory object: none. nums holds NULL and nothing lives at address 0.
Misuse: allocate_numbers(0) returns NULL through its n <= 0 guard, and main never checks the result. nums[0] = 42 then stores 4 bytes at address 0.
Terminology: NULL pointer dereference caused by an unchecked return value. This is not a lifetime violation, because no object ever existed.
Issue 1.2: SIGSEGV termination
Valgrind message: Process terminating with default action of signal 11 (SIGSEGV), Access not within mapped region at address 0x0
Classification: the kernel's response to Issue 1.1. It is not a separate Memcheck error, and ERROR SUMMARY counts 1 error.
Note: the "stack overflow" hint is generic boilerplate and does not apply to a fault at 0x0.
Issue 1.3: 1,024 bytes still reachable (not an error)
Allocation trace: malloc ← _IO_file_doallocate ← _IO_doallocbuf ← _IO_file_overflow ← _IO_file_xsputn ← puts ← main (0x400125E)
Memory object: stdout's buffer, owned by libc. It was allocated by the first output call, before the faulting store at 0x400128A.
Why it is not a leak: libc's stdout object still holds the pointer, so Valgrind reports it as "still reachable". Definitely, indirectly and possibly lost are all 0 bytes.
Why it is never freed: the buffer is normally freed at exit, but SIGSEGV kills the process before the exit handlers run (0 frees).
Terminology: still reachable at exit, no lost ownership.

Totals: 1 error from 1 context. The reachable block is not counted as an error.

2. aliasing_example

Command: valgrind ./aliasing_example

Memory object: the 20-byte heap block (5 ints) at 0x4a91480, allocated in make_numbers and freed by free(a) in main.

#   Valgrind message    Source statement    Offset in block Classification
2.1 Invalid read of size 4 at 0x40012F2 b[2] in printf("reading b[2]=%d")   8   Use-after-free (read)
2.2 Invalid write of size 4 at 0x4001312    b[3] = 1234 12  Use-after-free (write)
2.3 Invalid read of size 4 at 0x4001320 b[3] in printf("wrote b[3]=%d") 12  Use-after-free (read)
Lifetime violation
The block's lifetime ends at free(a).
b = a made b an alias holding the same address, so after the free both pointers dangle.
All three offsets are inside the original 20 bytes, so this is not a buffer overflow. It is a purely temporal error.
printf("... b=%p (dangling)") is not flagged, because the pointer value is never dereferenced.
Under Valgrind b[2] prints 22, because Memcheck does not overwrite freed memory and quarantines it.

Leak check: none. The block was freed once, and there was no double free.

Totals: 2 allocs, 2 frees (1,044 bytes). 3 errors from 3 contexts.

3. heap_example

Command: valgrind --leak-check=full ./heap_example

Issue 3.1: 6 bytes in 1 block definitely lost
Valgrind message: 6 bytes in 1 blocks are definitely lost, allocated at person_new (heap_example.c:21) ← main (heap_example.c:51)
Memory object: the 6-byte buffer holding "Alice\0", which is alice->name.
Misuse: person_free_partial(alice) only calls free(p), a shallow free. The only pointer to the name buffer was alice->name, inside the struct that was just freed. After that, no pointer to the buffer exists anywhere.
Terminology: leak due to lost ownership (shallow free of an owning struct).
Why "definitely" and not "indirectly" lost: indirectly lost applies to blocks reachable only through another lost block. Here the parent was freed, not leaked. If main had never freed alice, the struct would be definitely lost and the name indirectly lost.

Bob's struct and name were both freed correctly.

Totals: 5 allocs, 4 frees. The 4 frees are bob->name, bob, alice and the stdout buffer. 1 error from 1 context (the leak).

4. stack_example

Command: valgrind ./stack_example

Result: 0 errors from 0 contexts. 1 alloc and 1 free (the stdout buffer).
p_local and &marker are only used within their own frames' lifetimes.
Caveat: Memcheck does not track stack-frame lifetimes, so it would not catch a use-after-return. The clean result reflects the code, not a verified guarantee.
Valgrind's addresses differ from the native run, but the layout is the same (0x30 frame stride, 0x50 gap between &marker and &local_int).
