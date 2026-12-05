# Valgrind Report
 
Each finding is explained from the source code first. Valgrind's output is then used as confirmation, so the reasoning still stands if the tool output is removed.
 
Valgrind reports four error contexts: a NULL write in crash_example, three use-after-free accesses in aliasing_example, and a leak in heap_example. It also reports one block that is not an error, libc's stdout buffer. No run reported use of uninitialised memory. stack_example has 0 errors, but Memcheck does not track stack-frame lifetimes, so that result reflects the code and is not a verified guarantee.
 
Runs: crash_example used --leak-check=full --show-leak-kinds=all, heap_example used --leak-check=full, and aliasing_example and stack_example used plain valgrind. Only heap_example was built with -g, so only its traces show file and line. Valgrind's addresses differ from the native-run addresses in memory_maps.md because Valgrind replaces malloc and free and places the stack itself.
 
Terms: an "invalid read" or "invalid write" of size N is an access to an address that is not currently valid. "N bytes inside a block of size S free'd" means the access landed at offset N of a heap block that was already freed. "Definitely lost" means no pointer to the block exists anywhere at exit. "Still reachable" means the block is still allocated but a pointer to it exists, and it is not counted as an error.
 
## The stdout buffer
 
Every run shows a 1,024-byte heap block that the program code never allocates. The totals are: crash_example 1 alloc and 0 frees, stack_example 1 and 1, aliasing_example 2 and 2 (1,044 bytes, which is 20 + 1,024), and heap_example 5 and 4 (1,066 bytes, which is 42 + 1,024). The trace in crash_example shows the block comes from malloc called through the _IO_* functions from puts, so it is stdout's buffer, allocated at the first output call and owned by libc. GCC compiles a printf of a constant string ending in a newline into puts, which is why puts appears. The buffer is normally freed at exit.
 
## crash_example
 
Invalid write of size 4 at address 0x0 is a NULL pointer dereference (write). No memory object is involved, and Valgrind says the address is not stack'd, malloc'd or recently free'd. From the source alone: n is 0, allocate_numbers(0) returns NULL before malloc, main stores that in nums without checking, and nums[0] = 42 stores 4 bytes at address 0. This is a pointer with no object behind it, caused by an unchecked return value. It is not a use-after-free, because the object never existed, so its lifetime never began.
 
The SIGSEGV termination is the operating system's response to that write, not a second error. ERROR SUMMARY counts one error. Linux leaves address 0 unmapped, so the store causes a page fault and the kernel terminates the process (crash_report.md gives the full chain). The "stack overflow" hint in the output is generic text printed on every SIGSEGV and does not apply to a fault at address 0.
 
The 1,024 bytes still reachable are the stdout buffer. It is not a leak, because libc's stdout object still points to it, and definitely, indirectly and possibly lost are all 0. It was not freed because SIGSEGV terminates the process before the exit handlers run.
 
## aliasing_example
 
All three errors involve one object: the 20-byte heap block (5 ints) that make_numbers allocates and main frees with free(a). The errors are an invalid read of size 4 at offset 8 (the read of b[2]), an invalid write of size 4 at offset 12 (b[3] = 1234), and an invalid read of size 4 at offset 12 (the printf that reads b[3] back). Each is a use-after-free.
 
From the source alone: make_numbers returns the block's address and main stores it in a, which becomes the owner. b = a copies the pointer value, so a and b are aliases of one block. free(a) ends the block's lifetime, and b still holds the same address, so it is a dangling pointer. Every later dereference of b accesses a dead object. All three offsets are inside the original 20 bytes, so none is an overflow. These are purely temporal errors, and the allocation, the single free and the aliasing are all correct.
 
Valgrind confirms this. The word "free'd" plus the offset shows the access landed in an already-freed block, and the trace names the two sites: allocated in make_numbers, freed in main. Valgrind keeps freed blocks in quarantine instead of reusing them, which is why the accesses are reported reliably. The printf that prints b after the free is not reported, because it prints the pointer value without dereferencing it. The leak check finds nothing, since the block was freed exactly once with no double free.
 
The native run printed garbage for b[2] (-648837095) while Valgrind printed 22. The bug is the same in both, and the value read is arbitrary because the program reads a dead object. This is stale data from freed memory, not uninitialised memory, so Memcheck classifies it as an invalid read and not as an uninitialised-value error. The only dependable fact is that the access is invalid.
 
## heap_example
 
6 bytes in 1 block are definitely lost. This is a leak due to lost ownership, caused by a shallow free of an owning struct. The block is the 6-byte buffer holding "Alice", which is alice->name. Valgrind's trace says it was allocated in person_new at heap_example.c line 21, called from main at line 51, which is the person_new("Alice", 30) call.
 
From the source alone: person_new makes two blocks per person, the struct and a separate name buffer that p->name points to. The struct owns the name, so a correct release frees the name first and the struct second, as Bob's code does. For Alice, person_free_partial only frees the struct. The only pointer to the name buffer was alice->name, stored in the struct that was just freed, so after that no pointer to the buffer exists anywhere, although the block is still allocated. It leaked at free(alice), not when main returned.
 
It is "definitely lost" and not "indirectly lost" because indirectly lost means a block reachable only through another lost block. Here the parent struct was freed, not lost. If main had never freed alice at all, the struct would be definitely lost and the name indirectly lost. The accounting agrees: 5 allocations (four program blocks plus the stdout buffer) and 4 frees (bob->name, bob, alice and the stdout buffer), leaving the 6-byte block unmatched. The leak counts as one error because --leak-check=full was used.
 
## stack_example
 
0 errors. The only pointer, p_local = &local_int, points into its own frame and is used only while that frame is alive, so it never dangles. &marker is printed only during its own walk_stack call. Memcheck would not report a use-after-return, for example if dump_frame returned p_local and the caller dereferenced it, so the clean result comes from the code and not from the tool.
 
## How AI was used and where it was wrong
 
An AI assistant (Claude) classified the findings and revised its explanations as new output arrived. Its claims were treated as hypotheses and checked against the source and the traces.
 
It said the heap was empty in crash_example and stack_example and held one block in aliasing_example. Valgrind shows 1,024 extra bytes in every run. The AI counted only the malloc calls in the source and missed libc's stdout buffer.
 
It explained the garbage b[2] as glibc tcache metadata and the 0x20 native block spacing as the minimum glibc chunk. Under Valgrind b[2] prints 22 and the spacing is 0x50, because Valgrind replaces malloc and free. Those were details of the native allocator presented as if they were behaviour of the program.
 
It said the stdout buffer is allocated on the first printf. The trace shows puts, because GCC rewrites a printf of a constant string ending in a newline. The function named in the source is not necessarily the one that runs.
 
Its predictions of three errors in aliasing_example and 6 bytes definitely lost in heap_example matched the output. Still unverified: the other three programs probably also start with puts, but their traces were not captured.
