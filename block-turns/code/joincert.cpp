// joincert.cpp: certificates "stages 1+2 within T" for a list of centre classes, by joining words of k <= T-D moves with the depth-D table of stage 2.
// Geometry, table format and complete bad-matching search: Ethan Stanwood (MIT), via coverz_lib.h.  New here: the join, and the choice of words.
//   joincert LIST.raw OUT D K [FROM TO]     words of length <= K, budget T = D + K.  Needs S2_ALLFB=1, S2_DIR.
// Class (a, a1, b, par): a word that brings a onto one axis, then a rotation g to F/B, ends in a column q.  Wing set S works if its image is
// reached at depth D in q.  U = union over the chosen words.  The class is certified if NO pairing has all its 2,048 legal sets outside U.
// Counterexample loop: search; if a bad pairing appears, add the word that repairs it with the most reached sets; no such word = FAIL.
// OUT: one line per class: index, status, number of words, words (move numbers of BMV).
#include "coverz_lib.h"
struct W { const u64* tb; u8 n, m[10]; int k, a, g; u32 dens; u32 xo; MT f; };
int main(int ac, char** av) {
  setvbuf(stdout, 0, _IOLBF, 0); CHECK(ac >= 5, "usage"); int D = atoi(av[3]), K = atoi(av[4]); startWatchdog(); CHECK(ALLFB, "S2_ALLFB=1");
  Model M(2, EXT47); Cols C(M); const int nk = C.cl.size(); const size_t NS = M.sets.size(), BW = NS / 2 / 64 + 1;  // S and its complement are reached together (checked below), so only sets without position 23 are stored
  vector<array<u32, 4>> L; { FILE* f = fopen(av[1], "rb"); CHECK(f, "list"); array<u32, 4> r; while (fread(&r, 16, 1, f) == 1) L.push_back(r); fclose(f); }
  const size_t FEW = getenv("JC_FEW") ? atoi(getenv("JC_FEW")) : 100; const int BATCH = getenv("JC_BATCH") ? atoi(getenv("JC_BATCH")) : 16; const int TUNE = getenv("JC_TUNE") ? atoi(getenv("JC_TUNE")) : 8; const int INIT = getenv("JC_INIT") ? atoi(getenv("JC_INIT")) : 4; size_t from = ac > 6 ? atol(av[5]) : 0, to = ac > 6 ? min<size_t>(L.size(), atol(av[6])) : L.size();
  // transposed tables: one bitmap over all wing sets for each column class; words of length k use depth T-k
  const int TT = D + K, K2 = getenv("JC_K2") ? atoi(getenv("JC_K2")) : K; map<int, const u64*> TBS; map<int, vector<u32>> DENS;
  for (int D = TT - K; D >= TT - K2; D--) {
  string cache = string(getenv("S2_DIR")) + "/T_" + to_string(D) + ".bin"; int cf = open(cache.c_str(), O_RDONLY); u64* TB = cf >= 0 ? (u64*)mmap(0, nk * BW * 8, PROT_READ, MAP_SHARED | MAP_POPULATE, cf, 0) : (u64*)bigAlloc(nk * BW * 8); CHECK(TB != MAP_FAILED, "mmap");
  if (cf < 0) { size_t B = ((size_t)M.NC * C.nf * 2 + 7) / 8; string fn = string(getenv("S2_DIR")) + "/R_BTM_" + M.tag() + "_" + to_string(D) + ".bin"; int fd = open(fn.c_str(), O_RDONLY); CHECK(fd >= 0, "table");
    for (int q = 0; q < M.NC * C.nf; q++) CHECK(C.act[1][q] == q, "complement moves a column"); vector<vector<u32>> mem(M.NR); for (u32 i = 0; i < NS / 2; i++) mem[M.cls[i] >> 5].push_back(i);
    vector<array<u32, 32>> cq(nk); for (int k = 0; k < nk; k++) for (int a = 0; a < 32; a++) cq[k][a] = C.act[a][C.cl[k].c * C.nf + C.cl[k].i] * 2 + C.cl[k].p;
    par(M.NR, [&](size_t x, size_t y, int) { vector<u8> d(B); for (size_t r = x; r < y; r++) { CHECK(pread(fd, d.data(), B, r * B) == (ssize_t)B, "read");
      for (int k = 0; k < nk; k++) { u32 v = 0; for (int a = 0; a < 32; a++) v |= (u32)(d[cq[k][a] >> 3] >> (cq[k][a] & 7) & 1) << a; if (v) for (u32 i : mem[r]) if (v >> (M.cls[i] & 31) & 1) __atomic_fetch_or(&TB[k * BW + (i >> 6)], 1ull << (i & 63), __ATOMIC_RELAXED); } } });
    close(fd); FILE* f = fopen((cache + ".tmp").c_str(), "wb"); CHECK(f && fwrite(TB, 8, nk * BW, f) == nk * BW && !fclose(f), "cache"); rename((cache + ".tmp").c_str(), cache.c_str()); }
  vector<u32> dens(nk); u64 tot = 0; CHECK(M.sets[NS / 2 - 1] < 1u << 23 && M.sets[NS / 2] >> 23, "half"); for (u32 i = 0; i < NS / 2; i++) CHECK(M.sets[NS - 1 - i] == (M.sets[i] ^ ALL), "complement order"); par(nk, [&](size_t x, size_t y, int) { for (size_t k = x; k < y; k++) { u32 n = 0; for (size_t i = 0; i < BW; i++) n += __builtin_popcountll(TB[k * BW + i]); dens[k] = 2 * n; } });
  for (int k = 0; k < nk; k++) tot += (u64)dens[k] * C.cl[k].size; printf("table: %d column classes, %llu reached (S, column) pairs, %.0f s\n", nk, (unsigned long long)tot, el());
  TBS[D] = TB; DENS[D] = dens; }
  vector<int> ck(M.NC * C.nf * 2, -1), ca(M.NC * C.nf * 2, 0);
  for (int k = 0; k < nk; k++) for (int a = 31; a >= 0; a--) { int q = C.act[a][C.cl[k].c * C.nf + C.cl[k].i] * 2 + C.cl[k].p; ck[q] = k; int ai = -1; for (int b = 0; b < 32; b++) if ((int)C.act[b][q >> 1] * 2 + C.cl[k].p == C.cl[k].c * C.nf * 2 + C.cl[k].i * 2 + C.cl[k].p) { ai = b; break; } CHECK(ai >= 0, "act"); ca[q] = ai; }
  // distance of an 8-set of centre spots to an axis
  vector<MT> mx, mw; vector<u8> ms; for (int m = 0; m < NBM; m++) mx.push_back(mk(BMV[m].x)), mw.push_back(mk(BMV[m].w)), ms.push_back(sgnp(BMV[m].w));
  vector<u8> ds(1 << 24, 99); vector<u32> q = {FBs, UDs, RLs}; for (u32 x : q) ds[x] = 0; for (size_t h = 0; h < q.size(); h++) for (auto& m : mx) { u32 t = m(q[h]); if (ds[t] == 99) ds[t] = ds[q[h]] + 1, q.push_back(t); }
  CHECK(q.size() == 735471, "axis sets"); int gx[3]; const u32 AX[3] = {FBs, UDs, RLs}; vector<MT> sx, sw; for (int s = 0; s < 48; s++) sx.push_back(mk(SYM[s].x)), sw.push_back(mk(SYM[s].w));
  for (int z = 0; z < 3; z++) { gx[z] = -1; for (int s = 0; s < 48; s++) if (SYM[s].det == 1 && sx[s](AX[z]) == FBs) { gx[z] = s; break; } CHECK(gx[z] >= 0 && !sgnp(SYM[gx[z]].w), "rotation"); }
  vector<u32> B = ballots(); FILE* out = fopen(av[2], "w"); CHECK(out, "out"); atomic<long> tE(0), tA(0), tS(0), tR(0); auto us = [] { return (long)(el() * 1e6); }; mutex mu; long nc = 0, nf = 0, no = 0, done = 0; u64 sw_ = 0, nw_ = 0; int mxw = 0; double next = el() + 20, st = el();
  par(to - from, [&](size_t x, size_t y, int) { static thread_local unique_ptr<Search> S; if (!S) S.reset(new Search(M, 0));
    for (size_t z = x; z < y; z++) { auto& R = L[from + z]; vector<W> V; set<pair<int, array<u8, 24>>> seen; W w; w.n = 0; int lev = TT - K, cur = K; double t0 = el();
      function<void(u32, u32, u32, int, int)> dfs = [&](u32 a, u32 a1, u32 b, int p, int left) {
        if (!ds[a] && (cur == K || w.n == cur)) { int ax = a == FBs ? 0 : a == UDs ? 1 : 2, g = gx[ax]; int f = C.pos[M.fidx(sx[g](a1))], c = M.cidx(sx[g](b)); int qq = (c * C.nf + f) * 2 + p; W v = w; v.g = g; v.k = ck[qq]; v.a = ca[qq]; v.tb = TBS.at(lev); v.dens = DENS.at(lev)[v.k];
          array<u8, 24> pm; for (int i = 0; i < 24; i++) { int j = i; for (int h = 0; h < v.n; h++) j = BMV[v.m[h]].w[j]; pm[i] = SYM[M.g16[v.a >> 1]].w[SYM[g].w[j]]; } v.f = mk(pm.data()); v.xo = v.a & 1 ? ALL : 0;
          if (seen.insert({v.k * 2 + (v.a & 1), pm}).second) V.push_back(v); }
        if (left && !(cur > K && w.n == cur - 1 && !ds[a])) for (int m = 0; m < NBM; m++) { if (w.n && BMV[w.m[w.n - 1]].ax == BMV[m].ax && w.m[w.n - 1] >= m) continue; u32 t = mx[m](a); if (ds[t] > left - 1) continue; w.m[w.n++] = m; dfs(t, mx[m](a1), mx[m](b), p ^ ms[m], left - 1); w.n--; } };
      long q0 = us(); dfs(R[0], R[1], R[2], R[3], K); tE += us() - q0;
      if (V.size() < FEW && cur < K2) { cur++; lev--; dfs(R[0], R[1], R[2], R[3], cur); }
      stable_sort(V.begin(), V.end(), [](const W& a, const W& b) { return a.dens > b.dens; });
      vector<int> use; int stt = 1; fill(S->bm.begin(), S->bm.end(), 0);
      auto hit = [&](const W& v, u32 s) { u32 t = v.f(s); if (t >> 23) t ^= ALL; u32 i = M.rank(t); return v.tb[v.k * BW + (i >> 6)] >> (i & 63) & 1; };
      auto add = [&](int i) { long q0 = us(); use.push_back(i); const W& v = V[i]; for (u32 s = 0; s < NS / 2; s++) if (!(S->bm[s >> 6] >> (s & 63) & 1) && hit(v, M.sets[s])) { u32 r = NS - 1 - s; S->bm[s >> 6] |= 1ull << (s & 63); S->bm[r >> 6] |= 1ull << (r & 63); } tA += us() - q0; };
      for (int i = 0; i < INIT && i < (int)V.size(); i++) add(i);
      while (stt == 1) { long q1 = us(); S->limit = use.size() < 40 ? 3000000 : 2000000000; S->reset(R[3]); for (int i = 0; i < 24; i++) S->ord[i] = i; if (TUNE) S->tune(B, TUNE, 150); if (!S->bad && !S->over) S->all(B); tS += us() - q1; tR++;
        if (!S->bad && !S->over) { stt = 0; break; }
        if (S->over) { if (use.size() >= 40 || use.size() == V.size()) { if (S->limit > 1000000000) { stt = 3; break; } }
          int n = 0; for (int i = 0; i < (int)V.size() && n < 4; i++) if (!count(use.begin(), use.end(), i)) add(i), n++; if (!n) { S->limit = 2000000000; S->reset(R[3]); S->all(B); stt = S->bad ? 2 : S->over ? 3 : 0; } continue; }
        // repair the bad pairing
        int pr = signMS(S->badS, S->badT) ^ S->p; u32 s0 = 0; for (int i = 0; i < 12; i++) s0 |= 1u << S->badS[i]; vector<u32> LS; for (u32 k = 0; k < 4096; k++) if ((__builtin_popcount(k) & 1) == pr) { u32 t = s0; for (int i = 0; i < 12; i++) if (k >> i & 1) t ^= 1u << S->badS[i] | 1u << S->badT[i]; LS.push_back(t); }
        int f = -1; for (int i = 0; i < (int)V.size() && f < 0; i++) if (!count(use.begin(), use.end(), i)) for (u32 t : LS) if (hit(V[i], t)) { f = i; break; }
        if (f < 0 && cur < K2) { cur++; lev--; size_t o = V.size(); long q0 = us(); dfs(R[0], R[1], R[2], R[3], cur); tE += us() - q0; stable_sort(V.begin() + o, V.end(), [](const W& a, const W& b) { return a.dens > b.dens; }); for (int i = o; i < (int)V.size() && f < 0; i++) for (u32 t : LS) if (hit(V[i], t)) { f = i; break; } }
        if (f < 0) stt = 2; else { add(f); if (cur > K) for (int i = 0, n = 0; i < (int)V.size() && n < BATCH; i++) if (!count(use.begin(), use.end(), i)) add(i), n++; } }
      lock_guard<mutex> g(mu); fprintf(out, "%zu %s L%d %.2fs %zu/%zu", from + z, stt == 0 ? "CERT" : stt == 2 ? "FAIL" : "OPEN", cur, el() - t0, use.size(), V.size()); for (int i : use) { fprintf(out, " "); for (int h = 0; h < V[i].n; h++) fprintf(out, "%s%d", h ? "." : "", V[i].m[h]); } fprintf(out, "\n");
      (stt == 0 ? nc : stt == 2 ? nf : no)++; done++; sw_ += use.size(); nw_ += V.size(); mxw = max<int>(mxw, use.size()); if (el() > next) { next = el() + 60; fflush(out); printf("  %ld of %zu: %ld cert, %ld fail, %ld open, %.0f s\n", done, to - from, nc, nf, no, el()); } } }, 1);
  fclose(out); printf("thread-s: words %.0f, unions %.0f, searches %.0f (%ld)\n", tE / 1e6, tA / 1e6, tS / 1e6, (long)tR); printf("RESULT T=%d+%d classes %zu..%zu: %ld certified, %ld fail, %ld open; mean words used %.1f (max %d) of %.0f available; %.3f s wall per class, %.0f s\n", K, D, from, to, nc, nf, no, sw_ / (double)done, mxw, nw_ / (double)done, (el() - st) / done, el());
}
