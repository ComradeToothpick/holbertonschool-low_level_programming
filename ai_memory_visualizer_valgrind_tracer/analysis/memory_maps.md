# Memory Maps

Maps of what exists in memory, and for how long, in the four example programs. They are built from the source code and the native run output. Platform assumed: x86-64 Linux, glibc, 4-byte int, 8-byte pointers, stack growing toward lower addresses. Addresses are abbreviated (0x60db8ed7b420 becomes …b420), come from the native runs, and change between runs. Valgrind runs use different absolute addresses but show the same relationships.

Memory model: stack objects (locals and parameters) live in a function's frame and die when the function returns. The bytes may remain, but any later access is invalid. Heap objects live from malloc to free, independent of the function that called malloc. A pointer variable lives on the stack, while the block it points to lives on the heap, so the two have different lifetimes. Each heap block has one owner, the code responsible for calling free exactly once. Other pointers to the same block are aliases and do not own it. "Dead" below means that access is undefined behaviour, whatever bytes remain. Every process also holds a 1,024-byte heap block that libc allocates for stdout's buffer and owns. It is left out below and explained in valgrind_report.md.


## crash_example

main's frame holds nums (NULL) and n (0). main calls allocate_numbers(0), whose frame holds n, arr (NULL) and i. Because n is not positive, it returns NULL before reaching malloc, so no heap block is ever created, and its frame is popped. nums stays NULL. The statement nums[0] = 42 then writes 4 bytes to address 0x0, where no object exists, and the process is terminated. The later printf, free(nums) and return never run.

There is one pointer and no aliases. Had the allocation succeeded, ownership would have passed to main through the return value, and main would have to call free(nums). Here nothing is allocated, so there is nothing to own or free. Assumptions: a 4-byte int (Valgrind confirms a size-4 write), and an unknown optimisation level, which does not change the analysis.


## aliasing_example

main's frame holds a and b (both NULL) and n = 5. make_numbers(5) has its own frame with n, i and arr. malloc(20) creates a heap block at …b420, and arr points to it. A loop fills it with 0, 11, 22, 33 and 44. Returning arr copies the pointer value to main and pops the frame, so arr and i die, but the heap block survives because it was never part of the frame. (Returning the address of a local array would have left a dangling pointer, but this code does not do that.) a now owns the block. Then b = a makes b an alias: one block with two pointers, so a[2] and b[2] both read 22.

free(a) ends the block's lifetime. a and b still hold …b420, so both are dangling: the variables are alive on main's stack, but the object they point to is dead. Printing b as a value is harmless, but reading b[2] (bytes 8 to 11) and writing b[3] = 1234 (bytes 12 to 15) access a dead block. Nothing crashes because the memory is still mapped. The block was freed exactly once, so there is no leak, and b must not be freed again.

Assumptions: the block is 20 bytes, so both accesses were within bounds before the free and the bug is a lifetime error, not an overflow. The native run printed garbage for b[2] (-648837095) but Valgrind printed 22, so the value is arbitrary and allocator-specific. A glibc bookkeeping explanation for the garbage is unverified.


## heap_example

main's frame holds alice and bob (both NULL). person_new("Alice", 30) has a frame with name (pointing at the string literal, which lives in static memory until the program ends), age, i, len and p. It allocates a 16-byte Person struct at …0420, finds len = 5, allocates a 6-byte buffer at …0440, sets p->name to it, copies the characters and the terminator, sets age, and returns p. The frame is popped, but both heap blocks survive. Bob is built the same way, with the struct at …0460 and a 4-byte name buffer at …0480.

main owns each Person through alice and bob, and each Person owns its name buffer, so a correct release frees the name first and the struct second. Bob does this: free(bob->name), then free(bob). For Alice, person_free_partial only frees the struct (a shallow free). The only pointer to the name buffer was alice->name, stored in the block that was just freed, so from that moment no pointer to the 6-byte buffer exists anywhere, although it is still allocated. That is the leak, and it happens at free(alice), not when main returns. alice and bob end up holding dangling values that are never used.

There is no aliasing between the structs. The name parameter points at static memory, while p->name points at a separate heap copy, so freeing the copy is correct and freeing the literal would be an error. Assumptions: sizeof(Person) is 16 (8 for the pointer, 4 for age, 4 padding), which matches Valgrind's allocation total of 1,066 bytes (16 + 6 + 16 + 4 + 1,024). The 0x20 spacing between native blocks is a glibc detail, and Valgrind's spacing is 0x50.


## stack_example

main calls walk_stack(0, 3). Each walk_stack frame holds marker, equal to 10 times its depth, at …f0f4, …f0c4, …f094 and …f064 for depths 0 to 3 (native run). It lives until that call returns, so four markers are alive at depth 3.

Each walk_stack(d) calls dump_frame("enter", d), whose frame sits below it and holds local_int = 100 + d (at …f0a4, …f074, …f044, …f014), p_local = &local_int, and local_buf holding 'A' + d (at …f0b0, …f080, …f050, …f020). When dump_frame returns, its frame is popped and those three variables are dead. walk_stack(d+1)'s frame then takes the same region, because both are sibling calls made by walk_stack(d). Each walk_stack frame is 0x30 below the previous one. Depth 3 does not recurse.

On the way back, each walk_stack(d) calls dump_frame("exit", d). That is a new activation at the same addresses as the enter call, because it is called from the same frame at the same stack position, and its locals are recomputed. The identical values on the enter and exit lines are therefore not data that survived the return. marker is unchanged only because it has been alive the whole time. At the deepest point six frames are live: main, four walk_stack frames and one dump_frame.

p_local is an alias of &local_int inside one frame. That is safe because the pointer and its target have the same lifetime and the pointer never leaves the function. If dump_frame returned it, the caller would hold a dangling pointer. No pointer refers to another frame's variable. The 0x50 gap between &marker and &local_int exists because marker belongs to walk_stack(d) and local_int to the child frame below it. The program allocates no heap blocks of its own. Assumptions: dump_frame is not inlined and the build is unoptimised, which fits the layout but is not proven.


## How AI was used and where it was wrong

An AI assistant (Claude) drafted these maps in three rounds: from the run output only, then with the source code, then checked against Valgrind. Its claims were treated as hypotheses. It cannot run the programs, so with only the output it filled gaps with typical-behaviour guesses, and several were wrong.

For crash_example it said p was uninitialised and that *p was read. The source initialises nums to NULL, and nums[0] = 42 is a write, as Valgrind's "Invalid write" confirms. It also said no heap exists, but libc allocates a 1,024-byte stdout buffer.

For aliasing_example it put malloc in main and treated a[2] = 22 as a direct write. In fact malloc is in make_numbers, and a loop fills the array with multiples of 11. Its tcache explanation of the garbage value is unverified, since Valgrind printed 22.

For heap_example it said the leak was probably Bob, or a whole struct plus its name, and that the block became unreachable when main returned. Only Alice's name buffer leaks, and it becomes unreachable at free(alice).

For stack_example it said marker shared a frame with the other locals or was passed by pointer, that four frames are live at the deepest point, and that the exit values match because nothing was modified. In fact marker is a plain local of walk_stack, six frames are live, and dump_frame's locals are recomputed in a new activation at the same addresses.
