#!/bin/bash
# WORK is the full path of the folder `work` of BUILD.md: export WORK=... first
# zgr.sh: rerun of Stanwood's zg8_review steps reach, test and prove (good columns at depth 8), x86 build
cd $WORK/zr/upper/zg8_review; B=$WORK/bin; [ -x $B/prove ] || B=$WORK/zr/bin
W=$WORK/d/zgr; P=$WORK/data/pilot_s2z_btm8; L=$W/logs; mkdir -p $L
export ZR_BALL=$W/ball5.bin ZR_REACH=$W/reach8.txt ZR_THREADS=4; N="nice -n 15"
[ -f $L/reach.ok ] || { $N $B/reach $W/up4_map.txt $P/classes_BTM_ext47_all_8.txt $WORK/d/good8.bits $W/reach8.txt > $L/reach.log 2>&1 && touch $L/reach.ok || { tail -3 $L/reach.log; exit 1; }; }
tail -3 $L/reach.log
[ -f $L/test.ok ] || { $N $B/prove test 6 2 > $L/prove_test_1.log 2>&1 && $N $B/prove test 6 3 > $L/prove_test_2.log 2>&1 && $N $B/prove compare x 27355 29876 21459 13958 13372 20038 30471 29890 > $L/prove_compare.log 2>&1 && touch $L/test.ok || { tail -qn 3 $L/prove_*.log; exit 1; }; }
tail -qn 1 $L/prove_test_1.log $L/prove_test_2.log $L/prove_compare.log
for k in covered bad undecided; do $N $B/prove run $W/up4_map.txt $P/classes_BTM_ext47_all_8.txt $W/reach8.txt $k 0 1 $W/prove_$k.txt >> $L/prove_$k.log 2>&1 || { tail -3 $L/prove_$k.log; exit 1; }; tail -1 $L/prove_$k.log; done
echo PROVEDONE
