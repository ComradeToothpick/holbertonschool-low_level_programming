AI use disclosure:
AI was used to generate these analysis' initially based on the outputs alone, and then I went over the output and corrected the incorrect assumptions and removed spurious claims, then finally used AI to tidy up the formatting.

1. crash_example
main's frame: nums = NULL and n = 0, both explicitly initialized.
Call allocate_numbers(0): a new frame holds n = 0, arr = NULL and i = 0.
Early return: n <= 0 is true, so it returns NULL before malloc is reached. The frame is popped and arr and i die.
Heap: nothing. malloc is never called.
Crash: nums is NULL, and nums[0] = 42 is a store to address 0x0. That page is unmapped, so the kernel delivers SIGSEGV. The printf and free(nums) never run.
Lifetimes: nums and n live until the crash. There are no heap objects.

AI Assumptions:

Disproven: "p uninitialized at first". Both locals are initialized, and the pointer is called nums.
Disproven: "dereferencing *p" implied a read. It's a write (store).
Resolved: AI initially offered "helper returns NULL or p set directly", and it's the helper's n <= 0 guard.

2. aliasing_example
main's frame: a = NULL, b = NULL, n = 5.
make_numbers(5) frame: n, i and arr. It calls malloc(5 * 4), which is 20 bytes. In glibc that is a 32-byte chunk with 24 usable bytes, at …b420.
Fill loop: arr[0..4] = 0, 11, 22, 33, 44. The function returns arr, its frame is popped and arr dies, but the heap block survives.
Alias: a = …b420, then b = a copies the pointer. There is one block and two pointers, and a[2] == b[2] == 22.
free(a): the block goes back to the allocator, and a and b are both dangling with the same address. The block's lifetime has ended, but the pointer variables live on.
b[2] read: this is byte offset 8–11. Offsets 0–7 hold the next pointer and 8–15 hold the key.
b[3] = 1234: this is byte offset 12–15, the other half of that key field. It is within the original 20-byte request but dead memory. The page is still mapped, so there is no crash and printf reads back 1234.
Exit: main's frame is popped. There is no leak, because the one block was freed once. Valgrind should report three errors: an invalid read (b[2]), an invalid write (b[3]) and an invalid read (b[3] inside the second printf).

AI Assumptions:

Spurious Claim: "It most likely overlaps the tcache bookkeeping field written bu free, hence the garbage -648837095." This has been removed as it is purely speculation and not useful.
Disproven: "a = malloc(...) in main". The malloc is inside make_numbers.
Disproven: "a[2] = 22 is a write". It comes from the i * 11 loop, which fills all five elements.
Disproven: "at least 4 ints". It is exactly 5 ints, so b[2] and b[3] were in-bounds before the free.

3. heap_example

Person is 16 bytes: an 8-byte pointer, a 4-byte age and 4 bytes of padding.

main's frame: alice = NULL, bob = NULL.
person_new("Alice", 30): its frame holds name (pointing at the string literal in read-only data), age, i, len = 5 and p.
malloc(16) gives the struct at …0420.
malloc(6) gives the name buffer at …0440. The bytes are copied in with a '\0', then p->name = …0440 and age = 30.
The frame is popped and the literal stays alive for the whole program.
person_new("Bob", 41): the struct is at …0460 and the name buffer (malloc(4)) is at …0480.
Pointers: alice and bob point at their structs, and each name points at its own copy. There is no aliasing, and the name pointers do not point at the literals. The 0x20 spacing is there because 16-, 6- and 4-byte requests all fit the minimum 32-byte chunk.
Frees: free(bob->name) releases …0480 and free(bob) releases …0460, so Bob is fully released.
Leak: person_free_partial(alice) only runs free(alice), which releases …0420. alice->name at …0440 is never freed. Its only pointer lived inside the freed struct, so it is unreachable from that moment. Valgrind should report 6 bytes in 1 block as definitely lost.

AI Assumptions:

Disproven: "the leak is probably bob". Bob is fully freed and the leak is Alice's name.
Disproven: "the struct and name of at least one person leak". Only the name buffer leaks, and the struct is freed.
Disproven: "unreachable when main returns". The block becomes unreachable at free(alice).

4. stack_example

The key correction is that marker lives in walk_stack's frame, while local_int, p_local and local_buf live in dump_frame's frame.

main calls walk_stack(0, 3), whose frame holds marker = 0 at …f0f4.
It calls dump_frame("enter", 0). That is a short-lived child frame at a lower address, with local_int = 100 at …f0a4, p_local = …f0a4 and local_buf at …f0b0 holding "A". After printing, it returns and is popped, and then &marker is printed.
Because 0 < 3, walk_stack(1) runs in a new frame 0x30 lower, and the same pattern repeats down to depth 3.
Depth 3 does not recurse, so it calls dump_frame("exit", 3). That is a new call, and its locals are recomputed from depth. The call lands at the same addresses as the "enter" call because the stack is at the same position.
As each walk_stack(d) resumes, it calls dump_frame("exit", d) at the same addresses as its enter call. It then prints its marker, which is unchanged.
depth   marker (value)  local_int = p_local local_buf
0   …f0f4 (0)   …f0a4 (100) …f0b0 "A"
1   …f0c4 (10)  …f074 (101) …f080 "B"
2   …f094 (20)  …f044 (102) …f050 "C"
3   …f064 (30)  …f014 (103) …f020 "D"
Deepest point: the live frames are main, four walk_stack frames and one dump_frame.
The 0x50 gap: the marker to local_int distance reflects that dump_frame's frame sits below walk_stack's. The 0x30 stride applies only to walk_stack frames. dump_frame(d)'s frame sits in the region that walk_stack(d+1) later reuses, so its dead bytes get overwritten.
Pointers: p_local aliases &local_int within its own frame only. There is no heap.
Lifetimes:
marker lives from walk_stack(d)'s entry to its return, spanning the recursive call, so four are alive at once.
local_int, p_local and local_buf live for a single dump_frame call. That gives eight separate lifetimes (enter and exit at each of four depths), and none of them overlap.

AI Assumptions:

Disproven: "locals share a frame with marker", because they belong to different functions.
Disproven: "marker lives in the caller, probably passed by pointer". It's a plain local of walk_stack.
Disproven: "four frames live at the deepest point". It's six, counting main and the dump_frame.
Disproven: "exit values match because nothing was modified". The locals are recomputed in a fresh call at the same addresses. Only marker is written once and left alone.
