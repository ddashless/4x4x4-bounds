// dumpcert.cpp: input for recheck.cpp.  For chosen certificates: rebuild the union from the words written in the certificate file and
// write it out; for random and for hard pairings (hill climb towards few reached labellings) write one claimed route.
//   dumpcert LIST.raw CERTFILE STEP OUTPREFIX     every STEP-th line.   Uses Stanwood's Model/Cols (MIT) and our transposed tables.
#include "coverz_lib.h"
int main(int ac, char** av) {
  CHECK(ac == 5 && ALLFB, "usage"); startWatchdog(); Model M(2, EXT47); Cols C(M); const int nk = C.cl.size(); const size_t NS = M.sets.size(), BW = NS / 2 / 64 + 1;
  map<int, const u64*> TB; for (int D : {7, 8}) { int fd = open((string(getenv("S2_DIR")) + "/T_" + to_string(D) + ".bin").c_str(), O_RDONLY); void* p = mmap(0, nk * BW * 8, PROT_READ, MAP_SHARED, fd, 0); CHECK(fd >= 0 && p != MAP_FAILED, "table"); TB[D] = (u64*)p; }
  vector<array<u32, 4>> L; { FILE* f = fopen(av[1], "rb"); CHECK(f, "list"); array<u32, 4> r; while (fread(&r, 16, 1, f) == 1) L.push_back(r); }
  FILE *cf = fopen(av[2], "r"), *fu = fopen((string(av[4]) + ".bits").c_str(), "wb"), *fr = fopen((string(av[4]) + ".txt").c_str(), "w"); CHECK(cf && fu && fr, "files");
  for (int m = 0; m < NBM; m++) { fprintf(fr, "M %d %d %d %d", BMV[m].ax, BMV[m].i, BMV[m].j, BMV[m].t); for (int k = 0; k < 24; k++) fprintf(fr, " %d", BMV[m].w[k]); for (int k = 0; k < 24; k++) fprintf(fr, " %d", BMV[m].x[k]); fprintf(fr, "\n"); }
  char* ln = 0; size_t cap = 0; long no = 0; mt19937 rg(20261227);
  while (getline(&ln, &cap, cf) > 0) { if (no++ % atoi(av[3])) continue; vector<vector<int>> W; char* s = strtok(ln, " \n"); size_t id = atol(s); s = strtok(0, " \n"); CHECK(!strcmp(s, "CERT"), "not CERT"); for (int i = 0; i < 4; i++) s = strtok(0, " \n");
    for (; s; s = strtok(0, " \n")) { vector<int> v; for (char* p = s;; p++) { v.push_back(strtol(p, &p, 10)); if (*p != '.') break; } W.push_back(v); }
    auto R = L[id]; vector<u64> U(NS / 64 + 1); vector<vector<u64>> hitby;
    for (auto& w : W) { u32 a = R[0], a1 = R[1], b = R[2]; int p = R[3]; u8 pm[24]; for (int i = 0; i < 24; i++) pm[i] = i;
      for (int m : w) { MT x = mk(BMV[m].x); a = x(a), a1 = x(a1), b = x(b); p ^= sgnp(BMV[m].w); for (auto& q : pm) q = BMV[m].w[q]; }
      int g = -1; for (int s = 0; s < 48 && g < 0; s++) if (SYM[s].det == 1 && mk(SYM[s].x)(a) == FBs) g = s; CHECK(g >= 0, "word does not reach an axis");
      MT x = mk(SYM[g].x); int col = (M.cidx(x(b)) * C.nf + C.pos[M.fidx(x(a1))]) * 2 + p; for (auto& q : pm) q = SYM[g].w[q];
      int k = -1, act = 0; for (int i = 0; i < nk && k < 0; i++) if (C.cl[i].p == p) for (int h = 0; h < 32; h++) if ((int)C.act[h][col >> 1] == C.cl[i].c * C.nf + C.cl[i].i) { k = i; act = h; break; } CHECK(k >= 0, "column");
      for (auto& q : pm) q = SYM[M.g16[act >> 1]].w[q]; MT f = mk(pm); const u64* t = TB.at(14 - (int)w.size()) + k * BW; vector<u64> H(NS / 64 + 1);
      for (u32 i = 0; i < NS; i++) { u32 y = f(M.sets[i]); if (y >> 23) y ^= ALL; u32 r = M.rank(y); if (t[r >> 6] >> (r & 63) & 1) H[i >> 6] |= 1ull << (i & 63); }
      for (size_t i = 0; i < U.size(); i++) U[i] |= H[i]; hitby.push_back(H); }
    fwrite(U.data(), 8, U.size(), fu); fprintf(fr, "C %zu %u %u %u %u %zu\n", id, R[0], R[1], R[2], R[3], W.size());
    for (int z = 0; z < 2; z++) { u8 s[12], t[12]; vector<int> o(24); for (int i = 0; i < 24; i++) o[i] = i; shuffle(o.begin(), o.end(), rg); for (int i = 0; i < 12; i++) s[i] = o[2 * i], t[i] = o[2 * i + 1];
      auto legal = [&] { vector<u32> v; int pr = signMS(s, t) ^ (int)R[3]; u32 s0 = 0; for (u8 q : s) s0 |= 1u << q; for (u32 k = 0; k < 4096; k++) if ((__builtin_popcount(k) & 1) == pr) { u32 y = s0; for (int i = 0; i < 12; i++) if (k >> i & 1) y ^= 1u << s[i] | 1u << t[i]; v.push_back(y); } return v; };
      auto cnt = [&] { int n = 0; for (u32 y : legal()) { u32 r = M.rank(y); n += U[r >> 6] >> (r & 63) & 1; } return n; };
      int c = cnt(); if (z) for (int it = 0; it < 3000; it++) { int i = rg() % 12, j = rg() % 12; if (i == j) continue; u8 *A = &t[i], *B = rg() & 1 ? &t[j] : &s[j]; swap(*A, *B); int d = cnt(); if (d <= c) c = d; else swap(*A, *B); }
      CHECK(c, "bad pairing found"); bool ok = false; for (u32 y : legal()) { u32 r = M.rank(y); for (size_t h = 0; h < W.size() && !ok; h++) if (hitby[h][r >> 6] >> (r & 63) & 1) { fprintf(fr, "R %d %d", z, c); for (int i = 0; i < 12; i++) fprintf(fr, " %d %d", s[i], t[i]); fprintf(fr, " %u %zu", y, W[h].size()); for (int m : W[h]) fprintf(fr, " %d", m); fprintf(fr, "\n"); ok = true; } if (ok) break; } } }
  fclose(fu); fclose(fr); printf("done, %.0f s\n", el());
}
