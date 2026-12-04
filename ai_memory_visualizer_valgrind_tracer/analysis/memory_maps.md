ource has two functions that own stack variables, not one. walk_stack owns marker, and dump_frame owns local_int, local_buf and p_local. walk_stack recurses, but dump_frame is a short call made from it that returns before the recursion continues. Addresses below are shortened to the last three hex digits (0x7ffc6fa4c…).

Stack frames and local variables

Each walk_stack frame is 0x30 bytes below its caller's. Each dump_frame call happens just below its caller's walk_stack frame, in the same address range the next walk_stack frame will use later.

Slot (0x30 bytes)   walk_stack frame in this slot   dump_frame call that uses this slot
above   main (nothing printed)  none
S0 c630–c65f    walk_stack(0): marker=0 @ c654  none
S1 c600–c62f    walk_stack(1): marker=10 @ c624 dump_frame(…,0): local_int=100 @ c604, local_buf="A" @ c610, p_local→c604
S2 c5d0–c5ff    walk_stack(2): marker=20 @ c5f4 dump_frame(…,1): local_int=101 @ c5d4, local_buf="B" @ c5e0, p_local→c5d4
S3 c5a0–c5cf    walk_stack(3): marker=30 @ c5c4 dump_frame(…,2): local_int=102 @ c5a4, local_buf="C" @ c5b0, p_local→c5a4
S4 c570–c59f    never created (depth == max_depth)  dump_frame(…,3): local_int=103 @ c574, local_buf="D" @ c580, p_local→c574

The printed addresses are exact. The slot boundaries are my inference from the 0x30 stride. The pattern holds precisely: dump_frame(d)'s local_int is always 0x20 below where walk_stack(d+1)'s marker lives, and local_buf is 0x14 below it.

The same addresses in high-to-low order, now labelled by owner:

HIGH  …c654  marker     walk_stack(0) = 0
      …c624  marker     walk_stack(1) = 10
      …c610  local_buf  dump_frame(0) "A"
      …c604  local_int  dump_frame(0) = 100
      …c5f4  marker     walk_stack(2) = 20
      …c5e0  local_buf  dump_frame(1) "B"
      …c5d4  local_int  dump_frame(1) = 101
      …c5c4  marker     walk_stack(3) = 30
      …c5b0  local_buf  dump_frame(2) "C"
      …c5a4  local_int  dump_frame(2) = 102
      …c580  local_buf  dump_frame(3) "D"
LOW   …c574  local_int  dump_frame(3) = 103

The interleaving that looked like an anomaly before is just two functions' variables sharing a slot at different times.

Some things live in each slot but were never printed. These include return addresses, saved registers, the spilled arguments (depth, max_depth, label), the p_local variable itself (only its value was printed, not its address), and any padding. Also, only local_buf[0] and local_buf[1] are set, so local_buf[2..15] is uninitialized garbage.

Heap allocations

The program has no malloc or free, so none of its own variables are on the heap. printf, however, makes glibc allocate an internal stdout buffer on first use, typically 1,024 bytes on a terminal. It is freed at exit and no pointer in the code refers to it. Valgrind would usually report about 1 alloc and 1 free for that.

Pointer values and aliases
p_local aliases local_int within each dump_frame call, so *p_local and local_int are the same object. The trace shows p_local == &local_int every time.
local_buf decays to &local_buf[0]. This is the pointer that %p prints.
label points to a string literal ("enter" or "exit"), which lives in read-only static data, not on the stack. This is the one pointer that crosses frames, from the callee back to static memory.
&marker is only printed, never stored. Nothing else points into a walk_stack frame.
Addresses repeat across calls but are not the same object. For example, …c604 is dump_frame(…,0)'s local_int for both enter and exit, but they are two separate activations.
Object lifetimes

Time runs left to right. Each dump(...) row is one call to dump_frame.

                  1  2  3  4  5  6  7  8  9  10 11 12 13 14 15 16
walk_stack(0) S0  ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ 
walk_stack(1) S1        ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██ ██       
walk_stack(2) S2              ██ ██ ██ ██ ██ ██ ██ ██             
walk_stack(3) S3                    ██ ██ ██ ██                   
dump(enter,0) S1     ██                                           
dump(enter,1) S2           ██                                     
dump(enter,2) S3                 ██                               
dump(enter,3) S4                       ██                         
dump(exit,3)  S4                          ██                      
dump(exit,2)  S3                                ██                
dump(exit,1)  S2                                      ██          
dump(exit,0)  S1                                            ██
marker lives for the whole walk_stack call, from its entry to its return.
local_int, local_buf and p_local live only for a single dump_frame call. There are 8 such calls in total, each with fresh variables.
Slot S1 first holds dump_frame(enter,0), then walk_stack(1), then dump_frame(exit,0). The same happens in each lower slot.
