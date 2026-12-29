#!/bin/bash
# WORK is the full path of the folder `work` of BUILD.md: export WORK=... first
# jc.sh ARGS...: joincert with the usual settings
export S2_ALLFB=1 S2_DIR=${S2_DIR:-s2btm} S2_THREADS=4 S2_CAP_GB=14 JC_INIT=${JC_INIT:-16} JC_TUNE=${JC_TUNE:-2}
exec $WORK/bin/joincert "$@"
