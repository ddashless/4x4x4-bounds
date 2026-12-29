# 4x4x4: an upper bound for God's number

| Metric | Bound | Previously listed | Here | Proof | In Lean 4 |
|---|---|---|---|---|---|
| Block turns (BTM) | upper | 49 (Ethan Stanwood, December 2026) | **48** | [block-turns/PROOF.md](block-turns/PROOF.md) | no |

One move turns any block of neighbouring layers by any amount. The [God's Algorithm table](https://www.speedsolving.com/wiki/index.php/God%27s_Algorithm) of the speedsolving.com wiki showed 53 on 26 December 2026; the 49 is newer. We have no new lower bound.

**Status.** Computer proof. Nobody outside has reviewed it. The programs of ours and this text were written with an AI system. **Most of the work rests on Ethan Stanwood's programs**, see [Credits](#credits).

- The bound relies on the published result that the 3x3x3 needs at most 20 moves. It was not rerun here.
- The main scan comes from one program. It was checked by a separate search on a sample of 4,000 cases only. See [the limits](block-turns/PROOF.md#limits).

## Credits

Names are the ones shown on the pages. None of these people took part in this work or has reviewed it.

- **Ethan Stanwood** (jamf999): the programs for the stages, the model of the cube, the list of good columns at depth 8 and the search for the pairing stage, from his repository [rubik-4x4-gods-number-upper-bounds](https://github.com/jamf999/rubik-4x4-gods-number-upper-bounds). He proved 49 there, and wrote that his own work on 48 continues. Two of his files, slightly changed, and some lines of a third are in `block-turns/code/`, under his [MIT licence](block-turns/code/LICENSE-Stanwood.txt).
- **Shuang Chen**: the four stages and the 2,048 ways to name the wings ([post of September 2013](http://forum.cubeman.org/?q=node/view/525)). We know this from Stanwood's paper.
- **Chi-Hsuan Lee**: first published that the pairing stage needs at most 14 block turns, on 20 December 2026 ([repository](https://github.com/0xseanlee/rubik-4x4-lower-bounds)). Stanwood found it independently a few days later. We know this from Stanwood's repository.
- **Tomas Rokicki, Herbert Kociemba, Morley Davidson and John Dethridge**: [20 moves are enough for the 3x3x3](https://www.cube20.org/).

New here are the joined certificates (`joincert.cpp`), which bring stages 1 and 2 together from 15 moves to 14, and the separate check of them (`recheck.cpp`).
