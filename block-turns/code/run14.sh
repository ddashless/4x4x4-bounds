#!/bin/bash
# WORK is the full path of the folder `work` of BUILD.md: export WORK=... first
# run14.sh: certificates for all leftover BTM classes at T=14, in blocks of 5000; finished blocks are skipped
cd $WORK/d
for a in $(seq 0 5000 145184); do b=$((a+5000)); [ $b -gt 145185 ] && b=145185; o=scan/jc14/$a.txt; [ -f $o ] && continue
  JC_INIT=32 JC_BATCH=8 JC_TUNE=0 JC_K2=7 ./jc.sh scan/unc14s.raw $o.part 8 6 $a $b > logs/jc14_$a.log 2>&1 || exit 1; mv $o.part $o; tail -1 logs/jc14_$a.log; done
echo ALLDONE
