// decode_list.cpp: class numbers of scan2 -> raw records (a, a1, b, par), 4 x u32. Decoding as in Stanwood's rowcert_t.cpp (MIT).
#include "../upper/paper_combo/m12_common.h"
#include "../upper/paper_combo/m12_tables.h"
int main(int ac, char** av) {
  initGeometry(); initUnrank(); PMI.init(); vector<u32> A = unrankList(7, 3), B = unrankList(15, 7);
  FILE *f = fopen(av[1], "rb"), *o = fopen(av[2], "wb"); CHECK(f && o, "files"); u64 g, n = 0;
  while (fread(&g, 8, 1, f) == 1) { u64 row = g / (35 * 6435 * 2); u32 s = g % (35 * 6435 * 2), k = s >> 1, a = U8[PMI.rowRank[row]];
    u32 r[4] = {a, pdep24(1 | A[k / 6435] << 1, a), pdep24(1 | B[k % 6435] << 1, ALL ^ a), s & 1}; fwrite(r, 4, 4, o); n++; }
  fclose(o); printf("%llu classes\n", (unsigned long long)n);
}
