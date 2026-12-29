#!/bin/bash
# WORK is the full path of the folder `work` of BUILD.md: export WORK=... first
# recheck.sh STEP: separate-code check of every STEP-th certificate of each finished block not yet checked
cd $WORK/d
for f in scan/jc14/*.txt; do b=$(basename $f .txt); [ -f chk/r$b.log ] && continue
  S2_ALLFB=1 S2_DIR=s2btm S2_THREADS=1 S2_CAP_GB=6 nice -n 10 $WORK/bin/dumpcert scan/unc14s.raw $f $1 chk/c$b >/dev/null || exit 1
  nice -n 10 $WORK/bin/recheck chk/c$b 14 2 > chk/r$b.part || { tail -2 chk/r$b.part; exit 1; }; mv chk/r$b.part chk/r$b.log; rm chk/c$b.bits; echo "$b $(tail -1 chk/r$b.log)"; done
