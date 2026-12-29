# 4x4x4: at most 48 block turns

One move turns any block of neighbouring layers by any amount.

**Status.** Proved by a complete computer search, given the published 20 for the 3x3x3. Nobody outside has reviewed it, and it is not in Lean. Names and sources are in the [credits](../README.md#credits).

## Argument

The cube is solved in four stages. Their exact goals are defined in the paper in [Ethan Stanwood's repository](https://github.com/jamf999/rubik-4x4-gods-number-upper-bounds), whose programs are used here.

| Stages | What they do | Moves | Evidence |
|---|---|---|---|
| 1 and 2 | bring centres and wings to a state from which stage 3 can start | **14** together | complete search, described below. Stanwood's 49 uses 7 + 8 = 15 |
| 3 | pair the wings into edges and finish the centres | 14 | complete search, Stanwood's program, rerun by us |
| 4 | solve what is now a 3x3x3 | 20 | published, not rerun |

14 + 14 + 20 = 48.

There are 2,048 legal ways to name the wings, and any of them may be used for a position. That choice is what makes 14 possible.

## Stages 1 and 2 within 14

1. **Stage 2 tables.** `stage2z` lists what stage 2 reaches within 8 moves: 414,403,404,712 states, the same number as in Stanwood's paper.
2. **Good columns.** A column is a centre state together with a sign. It is *good* for d moves if, for every possible pairing of the wings, one of the 2,048 names is reached within d moves. The list for 8 moves is Stanwood's. The list for 7 moves is from our own run of his program (`classes_7.txt`). Columns that were not decided count as not good.
3. **Distances.** `s1p_metric` computes how far every centre state is from the columns good for 8, from those good for 7, and from the plain targets.
4. **Scan.** `scan2` goes through all 6,902,491,710 classes of centre states, for all three pairs of opposite colours. A class is settled if it is within 6 moves of a column good for 8, or within 7 moves of a column good for 7 or of a plain target. **145,185 classes are left over** (`unc14s.raw`: four 32-bit numbers for each, in shuffled order).
5. **Joined certificates.** For each class left over, `joincert` takes several first parts of 6 or 7 moves. For each it looks up which names of the wings can be finished within 14 moves in total, and joins these sets. A complete search then looks for a pairing whose legal names all lie outside the joined set. There is none, for any of the 145,185 classes: 0 failed and 0 open. The first parts are saved in `certificates/`.

## Checks

- **Every certificate, by separate code.** `recheck.cpp` has its own model of the cube. For all 145,185 certificates its own complete search finds no pairing outside the joined set. It also found all 291 bad pairings that were planted as a test (`logs/full_recheck_results.txt`). The joined sets themselves are built by `dumpcert` with Stanwood's model and the stage 2 tables. Two routes per certificate, 290,370 in all, were replayed move by move on the separate cube.
- **Good columns for 8 moves:** rerun with Stanwood's second set of programs. All 6,125 good columns have no bad pairing, 65 have one, and 6 undecided ones count as not good (`logs/reach.log`, `logs/prove_*.log`).
- **Plain targets at 7 moves:** all 24 columns with wing sign 1 hold (`logs/fam_btm7.log.xz`).
- **Distances:** the unit test of `s1p_metric` passed for all three tables. A plain search agreed to depth 3 for two of them. For the third, the columns good for 8, it agreed to depth 2 and then ran out of memory (`logs/ut_*.log`, `logs/raw_*.log`).
- **Scan:** 4,000 classes, half of them settled and half left over, were done again by a search without the tables, with 0 mismatches (`logs/scan14_check.log`).
- **Pairing stage:** the rerun gives the maximum 14 with all 28,165,294,080,000 states reached (`logs/ms3_pairing14.log`). Every layer size from depth 9 to 14 equals Stanwood's.

`python3 check_logs.py` checks in a few seconds that every class left over has exactly one certificate and passed the separate check. It does not repeat the search.

## Limits

- The 3x3x3 bound of 20 is published and was not rerun. If it were wrong, the 48 would fall with it.
- The scan comes from one program, and only a sample of 4,000 classes was checked by a separate search.
- The separate check covers the pairing part of every certificate. The joined sets come from the stage 2 tables, and of these only a sample of routes was replayed.
- Most of the code is Stanwood's, and the main programs all use his model of the cube. `recheck.cpp` has its own model and matches the 63 moves to it, but it does not redo the scan or the tables.
- `recheck.cpp` was written in the same project with the same AI system, so it is not an outside review.

## Running it again

[code/BUILD.md](code/BUILD.md) has the commands. The certificates take about 8 hours on 4 cores and the separate check about 18 hours. In the logs, paths of our machine were shortened to `work/`.
