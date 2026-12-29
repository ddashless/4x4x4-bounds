#!/bin/bash
# WORK is the full path of the folder `work` of BUILD.md: export WORK=... first
# ms3.sh: rerun of Stanwood's merged_stage3_btmc (pairing maximum in BTM, expected 14); continues from its checkpoint when started again
mkdir -p $WORK/d/ms3; cd $WORK/d
MS3_DIR=$WORK/d/ms3 MS3_SAVE=20 MS3_KEEP=1 $WORK/bin/ms3 >> logs/ms3.log 2>&1; echo "exit $?" | tee -a logs/ms3.log; tail -3 logs/ms3.log
