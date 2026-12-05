# Crash Report: crash_example
 
The program writes through a NULL pointer returned by allocate_numbers(0). The faulting instruction is at 0x400128A in main, the faulting address is 0x0, and the access is a 4-byte store. It was analysed with a native run and Valgrind 3.26.0.
 
## Description
 
main sets nums to NULL and n to 0, prints two lines (the first output call makes libc allocate its stdout buffer), then calls allocate_numbers(0). That function's check for n <= 0 returns NULL before malloc, so no heap block is created, and its frame is popped. main stores the result in nums without checking it, and nums[0] = 42 writes 4 bytes to address 0x0. The process is terminated at that statement, and the later printf, free(nums) and return never run.
 
Valgrind reports an invalid write of size 4 at 0x400128A, with address 0x0 not stack'd, malloc'd or recently free'd. It then reports termination by signal 11 for an access outside any mapped region. The program describes itself as a deliberate "deterministic NULL dereference". It is analysed here as a real defect so the fixes can be reused.
 
## Memory involved
 
The invalid access is the store through nums. The stack holds the pointer variable (nums and n are locals of main), but it is not the target, and allocate_numbers's frame was already popped at the return. The heap is not involved: malloc was never called, which is why Valgrind says the address is not malloc'd. The target, address 0x0, is in neither region. It is the unmapped first page of the address space.
 
The only heap block in the process is libc's 1,024-byte stdout buffer, allocated at the first puts. It is unrelated to the fault. It is never freed because the process is terminated before the exit handlers run, so Valgrind lists it as still reachable. On ownership: allocate_numbers allocates and returns the pointer, so on success main would own the array and have to call free(nums). Here no array exists, so there is nothing to free.
 
## Root cause
 
The direct cause is that main uses the return value of allocate_numbers without checking it. For n = 0 the function returns NULL, and nothing sits between that assignment and the dereference. The bug is the missing check after the call, and nums[0] = 42 is only where it shows up.
 
Two things contribute. The caller passes a degenerate size, n = 0. The callee also uses NULL to mean both "invalid argument" and "malloc failed", so the caller cannot tell them apart, and main handles neither. With a valid n and a successful malloc, the same write would be valid. If malloc failed, the same crash path would be taken.
 
## Why the access is invalid and why it is deterministic
 
In the language, a null pointer refers to no object, so dereferencing it has no valid target and the behaviour is undefined. On the machine, the store goes to virtual address 0. Linux deliberately leaves the lowest pages of every process unmapped (the limit is vm.mmap_min_addr), so NULL dereferences fail visibly instead of touching real data. The CPU's address translation finds no mapping for that page and raises a page fault. The kernel finds no valid region at that address and delivers SIGSEGV, and since no handler is installed, the default action terminates the process.
 
It is repeatable here because the input is a constant, the code path is fixed, address 0 is never mapped, and nothing depends on timing or address randomisation. Strictly the C standard calls it undefined behaviour, and the repeatability comes from the platform's policy. Not every invalid access crashes. In aliasing_example, freed heap memory stays mapped, so the use-after-free causes no fault and the value read varies between runs (garbage natively, 22 under Valgrind). Address 0 is guaranteed unmapped, so this access crashes every time.
 
Whiteboard version: n is the constant 0. allocate_numbers(0) returns NULL without calling malloc. nums is therefore NULL. nums[0] = 42 means writing to address 0. No page backs that address, so the CPU faults and the kernel terminates the process.
 
## Suggested fix
 
These are proposals and have not been applied. Because crash_example is a deliberate demonstration, apply them to a copy.
 
The primary fix is to test nums against NULL right after calling allocate_numbers, print an error to stderr and return a nonzero status before using it. This handles both n <= 0 and a real malloc failure. A second option is to validate the input where it originates, for example by requiring n > 0 or using a valid size such as 5. Then nums[0] = 42 is a valid write, and free(nums) releases the block. A design-level option is to return a status code and pass the pointer back through an out-parameter, so the caller can tell invalid arguments from allocation failure.
 
Expected results, not yet verified: with the check and n = 0, there is no invalid write and no SIGSEGV, the process exits with status 1, and the stdout buffer is freed at exit. With n = 5, nums[0] is written and printed and free(nums) releases the block, giving 0 errors, no leaks, and 2 allocs and 2 frees (the array and the stdout buffer).
 
## How AI was used and where it was wrong
 
An AI assistant (Claude) drafted this analysis from the run output, then the source code, then the Valgrind output. Its claims were treated as hypotheses and checked against the source and the traces. It cannot run the program, so when information was missing it supplied typical-behaviour guesses that had to be checked.
 
It said p was uninitialised at first and that *p was read. The source has nums = NULL, and nums[0] = 42 is a write, which Valgrind reports as "Invalid write". With only the output, the AI had guessed the variable name and its state. It said no heap objects ever exist, which is incomplete: Valgrind shows 1 alloc of 1,024 bytes, because libc allocates stdout's buffer even though the program's own code never allocates. It said that buffer is allocated on the first printf, but the trace shows puts, because GCC turns a printf of a constant string ending in a newline into puts.
