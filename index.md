AXIOM 1: DATA TRANSFER IS MEMORY MOVEMENT
AXIOM 2: KERNEL TRANSITIONS REQUIRE CONTEXT SWITCHES
AXIOM 3: MEASUREMENT DICTATES TRUTH

10MB FILE TRANSFER. CHUNK SIZE 4096 BYTES. 10485760 / 4096 = 2560 CHUNKS.

NAIVE LOOP: read() -> write().
CPU COPY 1: RAM -> USER SPACE (vfs_read).
CPU COPY 2: USER SPACE -> KERNEL SOCKET (vfs_write).

SENDFILE LOOP: sendfile().
CPU COPY: 0.
PAGE MAP: splice_direct_to_actor.

KPROBE AUDIT RESULTS:

NAIVE PID:
vfs_read: 2561. (2560 chunks + 1 EOF)
vfs_write: 2561.
sys_sendfile64: 0.
do_splice_direct: 0.

SENDFILE PID:
vfs_read: 0.
vfs_write: 1. (printf)
sys_sendfile64: 1.
do_splice_direct: 1.

vfs_read 2561 -> 0.
vfs_write 2561 -> 1.
sys_sendfile64 0 -> 1.
do_splice_direct 0 -> 1.

∴ ZERO-COPY DEMONSTRATED. CPU COPIES ELIMINATED.
