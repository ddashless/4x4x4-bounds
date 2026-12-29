#!/bin/bash
# WORK is the full path of the folder `work` of BUILD.md: export WORK=... first
# full.sh: separate-code check (dumpcert + recheck) of EVERY joined certificate, 500 per part, 4 parts at a time; run again to continue
cd $WORK/d; export S2_ALLFB=1 S2_DIR=s2btm S2_THREADS=1 S2_CAP_GB=6
one() { p=${1:?}; [ -f full/log/$p.log ] && return; t=$WORK/d/full/temp/$p
  nice -n 10 $WORK/bin/dumpcert scan/unc14s.raw full/in/$p 1 $t > $t.d 2>&1 && nice -n 10 $WORK/bin/recheck $t 14 1 > $t.part || { echo "FAILED $p"; tail -2 $t.d $t.part; return; }
  mv $t.part full/log/$p.log; rm -f "$WORK/d/full/temp/${p:?}.bits"; }
export -f one; ls full/in | xargs -P ${NPAR:-4} -I{} bash -c 'one {}'
echo "parts done: $(ls full/log | wc -l) of $(ls full/in | wc -l)"
