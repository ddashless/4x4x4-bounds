# Build and run: stages 1+2 within 14 block turns, stage 3 within 14

Based on Ethan Stanwood's programs (MIT), https://github.com/jamf999/rubik-4x4-gods-number-upper-bounds, commit `5718d8d14011521c883fd0c177a738c38678c79a` (25 December 2026). Tested on Linux x86-64 (AVX2, 4 threads, 16 GB RAM) with g++ and, for the two NEON programs, clang++.

His licence is in [LICENSE-Stanwood.txt](LICENSE-Stanwood.txt). It covers `coverz_lib.h`, `s2common.h` and his lines in `scan2_fast.diff`.

## Files in this folder that are his with small changes

- `coverz_lib.h`: his `programs/upper/merge12/coverz.cpp`. The only change: `main` is renamed `coverz_main`, so that the file can be included. It is not made from `coverz_desc.cpp`.
- `s2common.h`: his `programs/upper/merge12/s2common.h` with two changes: the include path of `up4.h`, and no 7 GB ceiling on `S2_CAP_GB`.
- `scan2_fast.diff`: change to his `programs/upper/paper_combo/pilot/scan2.cpp`. The environment variable `SC_FAST` leaves out the tallies per route. Lines marked `<` are his, lines marked `>` are the changed ones.

Ours: `joincert.cpp`, `dumpcert.cpp`, `decode_list.cpp` (all three use his cube model), `recheck.cpp` (own cube model), `mach_shim.h` (Linux stand-in for the macOS memory reader), `arm_neon_x86_shim.h` (NEON on x86).

## Layout and build
`code` is the path of this folder, `work` a new folder.

```bash
code=/path/to/code; mkdir work && cd work
git clone https://github.com/jamf999/rubik-4x4-gods-number-upper-bounds src
git -C src checkout 5718d8d14011521c883fd0c177a738c38678c79a
cp -r src/programs/upper src/programs/data .
mkdir -p mine bin shim/mach shim2 d
cp $code/*.cpp $code/coverz_lib.h $code/s2common.h mine/
cp $code/mach_shim.h shim/mach/mach.h; cp $code/arm_neon_x86_shim.h shim2/arm_neon.h
patch upper/paper_combo/pilot/scan2.cpp $code/scan2_fast.diff

F="-O3 -std=c++17 -march=native -w -include cstring -include cmath -include cstdarg -include climits -include numeric -include array -include atomic -include algorithm -include chrono -pthread"
cd upper
for p in merge12/stage2z paper_combo/pilot/{coverz_desc,colgood,famtable,s1p_metric,scan2,rowcert_t}; do
  g++ $F -I ../shim -o ../bin/$(basename $p) $p.cpp; done
cd ../mine
for p in decode_list joincert dumpcert; do g++ $F -I ../shim -I . -o ../bin/$p $p.cpp; done
g++ -O3 -std=c++17 -march=native -w -o ../bin/recheck recheck.cpp
cd ../upper      # stage 3
clang++ -O3 -std=c++17 -march=native -w -DF_NOCACHE=F_GETFD -I ../shim2 -I ../shim -pthread -o ../bin/ms3 merged_stage3_btmc.cpp
```

## Run (all in `work/d`)
```bash
cd ../d; export CUBE_DATA=$PWD; mkdir -p s2btm zg7 zg8 p12 scan
# 1. Stage 2, BTM, move set ext47, all F/B classes, to depth 8; saves the tables for 7 and 8
S2_ALLFB=1 S2_DIR=s2btm S2_THREADS=4 S2_CAP_GB=6.5 S2_SAVE="7 8" ../bin/stage2z 2 ext47 8
# 2. Good columns at depth 7 (own run) and depth 8 (his published class list)
S2_ALLFB=1 S2_DIR=s2btm S2_THREADS=3 S2_CAP_GB=6.5 S2_NODES=2e7 S2_SECONDS=900 ../bin/coverz_desc 2 ext47 7 s2btm/classes_7.txt
S2_ALLFB=1 ../bin/colgood 2 ext47 s2btm/classes_7.txt good7.bits 0
S2_ALLFB=1 ../bin/colgood 2 ext47 ../data/pilot_s2z_btm8/classes_BTM_ext47_all_8.txt good8.bits 0
# 3. Stage 1 distances: to the columns good for 8, to the columns good for 7, to the plain targets
export M12_MEMCAP=6500000000 M12_THREADS=4
S1P_DIR=zg8 S1P_GOOD=good8.bits S1P_SNAP=6 ../bin/s1p_metric BTM zg build
S1P_DIR=zg7 S1P_GOOD=good7.bits S1P_SNAP=7 ../bin/s1p_metric BTM zg build
S1P_DIR=p12 S1P_SNAP=7 ../bin/s1p_metric BTM p12 build
# 4. Scan at 14: leaves 145,185 of 6,902,491,710 classes
SC_FAST=1 SC_ROUTES="p12:p12:7,zg:zg8:6:good8.bits,zg:zg7:7:good7.bits" ../bin/scan2 BTM 14 scan scan unc14.bin
# 5. List as 4 x u32 per class, then shuffled so that blocks take equal time
../bin/decode_list scan/unc14.bin scan/unc14.raw
python3 -c "
import random
d=open('scan/unc14.raw','rb').read(); r=[d[i:i+16] for i in range(0,len(d),16)]
random.seed(14); o=list(range(len(r))); random.shuffle(o)
open('scan/unc14s.raw','wb').write(b''.join(r[i] for i in o))"
# 6. Joined certificates: words of 6 with the depth 8 table, words of 7 with the depth 7 table.
#    Arguments: list, output, 8, 6, first index, last index + 1. run14.sh does this in blocks of 5,000.
S2_ALLFB=1 S2_DIR=s2btm S2_THREADS=4 S2_CAP_GB=14 JC_INIT=32 JC_BATCH=8 JC_TUNE=0 JC_K2=7 \
  ../bin/joincert scan/unc14s.raw scan/certs.txt 8 6 0 145185
# 7. Separate-code check of every certificate (full.sh does this in parts of 500)
S2_ALLFB=1 S2_DIR=s2btm S2_THREADS=1 S2_CAP_GB=6 ../bin/dumpcert scan/unc14s.raw scan/certs.txt 1 scan/chk
../bin/recheck scan/chk 14 1
# 8. Stage 3 maximum (14); goes on from its checkpoint when started again
mkdir -p ms3; MS3_DIR=$PWD/ms3 MS3_SAVE=20 MS3_KEEP=1 ../bin/ms3
```

Expected: step 4 leaves 145,185 classes; step 6 gives CERT for every class, 0 FAIL, 0 open; step 7 finds no bad pairing apart from the planted one; step 8 gives maximum 14 and 28,165,294,080,000 states.

Times on 4 threads: step 6 about 8 hours, step 7 about 18 hours. For step 7 use parts: one run over the whole list would write one very large file.

Other checks we ran: `famtable 2 7 24 1800` (plain targets), `s1p_metric BTM zg|p12 unittest` and `rawcheck 3`, `scan2 BTM 14 check scan unc14.bin 4000 5` (same `SC_ROUTES`), and his `zg8_review` programs (`zgr.sh`).

The `.sh` files in this folder need the variable `WORK`, the full path of the folder `work` above. They were edited for this repository (paths only) and not run again afterwards. `full.sh` expects the certificates split into files of 500 lines in `d/full/in/`, and the folders `d/full/log/` and `d/full/temp/`. `zgr.sh` expects a copy of his `programs` folder in `zr/`, and his programs `reach` and `prove` built from `upper/zg8_review` with the NEON shim.
