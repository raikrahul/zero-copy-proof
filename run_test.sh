#!/bin/bash
echo "=== ZERO COPY TEST SUITE ==="

# Cleanup old runs
rm -f go.txt
sudo dmesg -C

echo "1. Building binaries..."
gcc naive_copy.c -o naive_copy
gcc sendfile_copy.c -o sendfile_copy

echo "2. Running NAIVE baseline..."
./naive_copy > naive_output.txt &
NAIVE_PID=$!
echo "   Naive PID is $NAIVE_PID"
sleep 0.5
echo "1" | sudo -S insmod zcopy_audit.ko target_pid=$NAIVE_PID
touch go.txt
wait $NAIVE_PID
echo "1" | sudo -S rmmod zcopy_audit
rm -f go.txt

echo "3. Running SENDFILE proof..."
./sendfile_copy > sendfile_output.txt &
SENDFILE_PID=$!
echo "   Sendfile PID is $SENDFILE_PID"
sleep 0.5
echo "1" | sudo -S insmod zcopy_audit.ko target_pid=$SENDFILE_PID
touch go.txt
wait $SENDFILE_PID
echo "1" | sudo -S rmmod zcopy_audit
rm -f go.txt

echo "=== RESULTS (DMESG KERNEL TRACE) ==="
sudo dmesg | grep "ZCOPY"
