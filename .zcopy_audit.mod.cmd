savedcmd_zcopy_audit.mod := printf '%s\n'   zcopy_audit.o | awk '!x[$$0]++ { print("./"$$0) }' > zcopy_audit.mod
