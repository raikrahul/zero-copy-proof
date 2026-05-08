#include <linux/module.h>
#include <linux/kprobes.h>
#include <linux/sched.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Antigravity");
MODULE_DESCRIPTION("Zero-Copy Syscall Auditor");

static int target_pid = -1;
module_param(target_pid, int, 0644);

static long vfs_read_count = 0;
static long vfs_write_count = 0;
static long sendfile_count = 0;
static long splice_count = 0;

static int handler_pre_read(struct kprobe *p, struct pt_regs *regs) {
    if (current->pid == target_pid) {
        __sync_fetch_and_add(&vfs_read_count, 1);
    }
    return 0;
}

static int handler_pre_write(struct kprobe *p, struct pt_regs *regs) {
    if (current->pid == target_pid) {
        __sync_fetch_and_add(&vfs_write_count, 1);
    }
    return 0;
}

static int handler_pre_sendfile(struct kprobe *p, struct pt_regs *regs) {
    if (current->pid == target_pid) {
        __sync_fetch_and_add(&sendfile_count, 1);
    }
    return 0;
}

static int handler_pre_splice(struct kprobe *p, struct pt_regs *regs) {
    if (current->pid == target_pid) {
        __sync_fetch_and_add(&splice_count, 1);
    }
    return 0;
}

static struct kprobe kp_read = { .symbol_name = "vfs_read", .pre_handler = handler_pre_read };
static struct kprobe kp_write = { .symbol_name = "vfs_write", .pre_handler = handler_pre_write };
static struct kprobe kp_sendfile = { .symbol_name = "__x64_sys_sendfile64", .pre_handler = handler_pre_sendfile };
static struct kprobe kp_splice = { .symbol_name = "do_splice_direct", .pre_handler = handler_pre_splice };

static int __init zcopy_audit_init(void) {
    if (target_pid == -1) {
        pr_err("[ZCOPY] Error: Must supply target_pid=\n");
        return -EINVAL;
    }

    register_kprobe(&kp_read);
    register_kprobe(&kp_write);
    register_kprobe(&kp_sendfile);
    register_kprobe(&kp_splice);

    pr_info("[ZCOPY] Started tracing PID %d\n", target_pid);
    return 0;
}

static void __exit zcopy_audit_exit(void) {
    unregister_kprobe(&kp_read);
    unregister_kprobe(&kp_write);
    unregister_kprobe(&kp_sendfile);
    unregister_kprobe(&kp_splice);
    
    pr_info("[ZCOPY] Stopped tracing PID %d. Stats:\n", target_pid);
    pr_info("[ZCOPY] vfs_read hits: %ld (CPU context switch)\n", vfs_read_count);
    pr_info("[ZCOPY] vfs_write hits: %ld (CPU context switch)\n", vfs_write_count);
    pr_info("[ZCOPY] sys_sendfile64 hits: %ld (Zero-copy entry)\n", sendfile_count);
    pr_info("[ZCOPY] do_splice_direct hits: %ld (Zero-copy payload mapping)\n", splice_count);
}

module_init(zcopy_audit_init);
module_exit(zcopy_audit_exit);
