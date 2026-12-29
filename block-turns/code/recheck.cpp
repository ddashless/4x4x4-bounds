// recheck.cpp: check of joincert certificates with separate code.  Own cube model from 3-D coordinates; uses no code or table of the first program.
//   recheck PREFIX T [NPLANT]    reads PREFIX.txt and PREFIX.bits (written by dumpcert)
// 1. The 63 move permutations of the file are matched to block turns of a real cube (one bijection for wings, one for centres).
// 2. Every claimed route (R line) is replayed: word, then an own two-sided search for the rest within T moves, for that wing set.
// 3. For every union: own complete search for a pairing whose 2,048 legal sets all lie outside the union.  Planted bad pairings must be found.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <random>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
using namespace std; typedef uint32_t u32; typedef uint64_t u64; typedef array<int, 3> V3; typedef array<int, 24> P;
#define REQ(x, s) do { if (!(x)) { printf("FAILED: %s\n", s); exit(1); } } while (0)
// pieces: wings = edge cubies (two coordinates +-3, one +-1), centres = (one +-3, two +-1)
vector<V3> Wg, Ce; map<V3, int> wi, ci;
V3 rotv(V3 v, int ax, int t) { int b = (ax + 1) % 3, c = (ax + 2) % 3; while (t--) { int x = v[b]; v[b] = -v[c]; v[c] = x; } return v; }
struct Mov { P w, x; int ax; };
Mov turn(int ax, int lo, int hi, int t) { Mov m; m.ax = ax; auto f = [&](V3 v) { int l = (v[ax] + 3) / 2; return l >= lo && l <= hi ? rotv(v, ax, t) : v; }; for (int i = 0; i < 24; i++) m.w[i] = wi[f(Wg[i])], m.x[i] = ci[f(Ce[i])]; return m; }
u32 ap(const P& p, u32 s) { u32 r = 0; for (; s; s &= s - 1) r |= 1u << p[__builtin_ctz(s)]; return r; }
int sgn(const P& p) { int s = 0; for (int i = 0; i < 24; i++) for (int j = 0; j < i; j++) s ^= p[j] > p[i]; return s; }
// bijection h with h(his move) = my move for all 63, h(0) = r; empty if none
bool match(const vector<P>& his, const vector<P>& my, int r, P& h) { h.fill(-1); h[0] = r; vector<int> q = {0}; for (size_t k = 0; k < q.size(); k++) for (int m = 0; m < 63; m++) { int a = his[m][q[k]], b = my[m][h[q[k]]]; if (h[a] < 0) h[a] = b, q.push_back(a); else if (h[a] != b) return false; } set<int> s(h.begin(), h.end()); return q.size() == 24 && s.size() == 24; }
u32 AX[3], LOWS; int DP[24]; vector<Mov> R24; vector<Mov> Mv; vector<Mov> Keep;  // Keep = rotations that fix the F/B axis (axis 2)
struct St { u32 S, C, F; int p; };
u64 key(const St& s) { u64 b = ~0ull; for (auto& r : Keep) { u32 S = ap(r.w, s.S), C = ap(r.x, s.C), F = ap(r.x, s.F); static int id[24]; static bool in = 0; if (!in) { int k = 0; for (int i = 0; i < 24; i++) if (AX[2] >> i & 1) id[i] = k++; k = 0; for (int i = 0; i < 24; i++) if (!(AX[2] >> i & 1)) id[i] = k++; in = 1; }
    u64 v = 0; for (u32 x = C; x; x &= x - 1) v |= 1ull << id[__builtin_ctz(x)]; for (u32 x = F; x; x &= x - 1) v |= 1ull << (16 + id[__builtin_ctz(x)]); v = v << 25 | S << 1 | s.p; b = min(b, v); } return b; }
struct Step { P w, x; int q; }; vector<Step> Sp;  // block turn followed by the re-grip that puts the special colours back on axis 2
void grow(vector<St>& fr, unordered_set<u64>& seen) { vector<St> n; for (auto& s : fr) for (auto& m : Sp) { St t = {ap(m.w, s.S), ap(m.x, s.C), ap(m.x, s.F), s.p ^ m.q}; if (seen.insert(key(t)).second) n.push_back(t); } fr.swap(n); }
// own search for a bad pairing: s0 = lower positions; pairs assigned from the highest lower position down, candidates tested on the spot
const u64* U; vector<u32> RK; bool in(u32 s) { u32 r = RK[s]; return U[r >> 6] >> (r & 63) & 1; }
int par; u64 nodes; int fs[12], ft[12]; bool found;
int pairSign(const int* s, const int* t) { P p; int k = 0; for (int i = 0; i < 24; i++) if (LOWS >> i & 1) p[i] = s[k], p[DP[i]] = t[k], k++; return sgn(p); }
void go(int d, u32 s0, u32 freeT, vector<u32>& ev, vector<u32>& od, int c, const int* lows) {  // ev/od: s0 changed by an even/odd number of assigned swaps
  if (found) return; nodes++; if (d < 0) { if (pairSign(fs, ft) == (par ^ c)) found = true; return; }
  int s = lows[d]; for (u32 v = freeT & ~((2u << s) - 1); v; v &= v - 1) { int t = __builtin_ctz(v); u32 w = 1u << s | 1u << t; vector<u32> e2 = ev, o2 = od; for (u32 x : od) e2.push_back(x ^ w); for (u32 x : ev) o2.push_back(x ^ w);
    const auto& chk = c ? o2 : e2; bool ok = true; for (size_t k = c ? od.size() : ev.size(); k < chk.size() && ok; k++) ok = !in(chk[k]); if (!ok) continue; fs[d] = s; ft[d] = t; go(d - 1, s0, freeT & ~(1u << t), e2, o2, c, lows); if (found) return; } }
bool badPairing(int p) { par = p; found = false; nodes = 0; vector<u32> st; for (int c = 0; c < 2; c++) for (u32 s = 1; s < 1u << 24; s++) { if (__builtin_popcount(s) != 12 || !(s & 1) || s >> 23) continue; if (!c && in(s)) continue; int b = 0; bool ok = true; for (int i = 0; i < 24 && ok; i++) b += s >> i & 1 ? 1 : -1, ok = b >= 0; if (!ok) continue;
      int l[12], k = 0; for (int i = 0; i < 24; i++) if (s >> i & 1) l[k++] = i; vector<u32> e = {s}, o; go(11, s, 0xffffff ^ s, e, o, c, l); if (found) return true; } return false; }
int main(int ac, char** av) {
  setvbuf(stdout, 0, _IOLBF, 0); string pre = av[1]; int T = atoi(av[2]), NP = ac > 3 ? atoi(av[3]) : 3;
  for (int x = -3; x <= 3; x += 2) for (int y = -3; y <= 3; y += 2) for (int z = -3; z <= 3; z += 2) { int n = (abs(x) == 3) + (abs(y) == 3) + (abs(z) == 3); V3 v = {x, y, z}; if (n == 2) wi[v] = Wg.size(), Wg.push_back(v); if (n == 1) ci[v] = Ce.size(), Ce.push_back(v); } REQ(Wg.size() == 24 && Ce.size() == 24, "pieces");
  vector<P> hw, hx; vector<array<int, 4>> id; FILE* f = fopen((pre + ".txt").c_str(), "r"); REQ(f, "input"); char tg[4]; for (int m = 0; m < 63; m++) { array<int, 4> a; P w, x; REQ(fscanf(f, "%3s %d %d %d %d", tg, &a[0], &a[1], &a[2], &a[3]) == 5 && *tg == 'M', "move line"); for (int& v : w) REQ(fscanf(f, "%d", &v) == 1, "w"); for (int& v : x) REQ(fscanf(f, "%d", &v) == 1, "x"); hw.push_back(w); hx.push_back(x); id.push_back(a); }
  // conventions: the direction of layers and turns may differ on each axis
  P HW, HX; int nconv = 0; for (int cv = 0; cv < 64 && !nconv; cv++) { vector<P> mw, mx; Mv.clear(); for (auto& a : id) { int fl = cv >> a[0] & 1, ft = cv >> (3 + a[0]) & 1; Mov m = turn(a[0], fl ? 3 - a[2] : a[1], fl ? 3 - a[1] : a[2], ft ? 4 - a[3] : a[3]); mw.push_back(m.w); mx.push_back(m.x); Mv.push_back(m); }
    for (int r = 0; r < 24 && !nconv; r++) if (match(hw, mw, r, HW)) for (int s = 0; s < 24; s++) if (match(hx, mx, s, HX)) { nconv++; break; } } REQ(nconv, "moves are not the block turns of a cube"); printf("move permutations match a real 4x4x4 cube\n");
  for (int a = 0; a < 3; a++) { AX[a] = 0; for (int i = 0; i < 24; i++) if (abs(Ce[i][a]) == 3) AX[a] |= 1u << i; }
  { set<P> seen; vector<Mov> q; Mov e; for (int i = 0; i < 24; i++) e.w[i] = e.x[i] = i; q.push_back(e); seen.insert(e.w); for (size_t k = 0; k < q.size(); k++) for (int a = 0; a < 3; a++) { Mov r = turn(a, 0, 3, 1), n; for (int i = 0; i < 24; i++) n.w[i] = r.w[q[k].w[i]], n.x[i] = r.x[q[k].x[i]]; if (seen.insert(n.w).second) q.push_back(n); } R24 = q; REQ(q.size() == 24, "24 rotations"); for (auto& r : R24) { REQ(!sgn(r.w), "rotation is odd on wings"); if (ap(r.x, AX[2]) == AX[2]) Keep.push_back(r); } REQ(Keep.size() == 8, "8 rotations"); }
  // group of the later stages: half turns of every block, quarter turns of the outer layers of axes 0 and 1
  vector<Mov> H; for (int a = 0; a < 3; a++) for (int l = 0; l < 4; l++) { H.push_back(turn(a, l, l, 2)); if (a < 2 && (l == 0 || l == 3)) H.push_back(turn(a, l, l, 1)); }
  LOWS = 1; for (int z = 0; z < 24; z++) for (auto& m : H) LOWS |= ap(m.w, LOWS); REQ(__builtin_popcount(LOWS) == 12, "low positions"); for (int i = 0; i < 24; i++) { V3 v = Wg[i]; for (int& c : v) if (abs(c) == 1) c = -c; DP[i] = wi[v]; REQ((LOWS >> i & 1) != (LOWS >> DP[i] & 1), "one low position per edge"); }
  for (auto& m : H) REQ(ap(m.x, AX[2]) == AX[2] && ap(m.x, AX[0]) == AX[0] && !sgn(m.w), "group keeps the goal");
  u32 F0 = 0; for (int i = 0; i < 24; i++) if (Ce[i][2] == 3) F0 |= 1u << i; set<u32> orb = {F0}; for (int z = 0; z < 12; z++) for (u32 s : set<u32>(orb)) for (auto& m : H) orb.insert(ap(m.x, s)); REQ(orb.size() == 12, "12 patterns");
  for (int a = 0; a < 3; a++) for (int i = 0; i < 4; i++) for (int j = i; j < 4; j++) if (j - i < 3) for (int t = 1; t < 4; t++) { Mov m = turn(a, i, j, t); u32 z = ap(m.x, AX[2]); for (auto& r : R24) if (ap(r.x, z) == AX[2]) { Step s; for (int k = 0; k < 24; k++) s.w[k] = r.w[m.w[k]], s.x[k] = r.x[m.x[k]]; s.q = sgn(m.w); Sp.push_back(s); break; } } printf("%zu block turns keep the special colours on an axis\n", Sp.size());
  // backward from the goals; the goal set is closed under H and under the 8 rotations
  vector<unordered_set<u64>> G; unordered_set<u64> seen; vector<St> fr; for (u32 S : {LOWS, 0xffffffu ^ LOWS}) for (u32 C : {AX[0], AX[1]}) for (u32 F : orb) { St s = {S, C, F, 0}; if (seen.insert(key(s)).second) fr.push_back(s); }
  set<u64> gk(seen.begin(), seen.end()); for (u32 S : {LOWS, 0xffffffu ^ LOWS}) for (u32 C : {AX[0], AX[1]}) for (u32 F : orb) for (auto& r : Keep) { St s = {ap(r.w, S), ap(r.x, C), ap(r.x, F), 0}; REQ(gk.count(key(s)), "goals closed under rotations"); REQ(s.S == LOWS || s.S == (0xffffff ^ LOWS), "rotation keeps low"); }
  int BD = 4; for (int d = 1; d <= BD; d++) grow(fr, seen); printf("backward ball, %d moves: %zu states up to rotation\n", BD, seen.size());
  // wing set numbering of the bits file: by numeric order of his positions
  RK.assign(1 << 24, 0); { u32 n = 0; for (u32 s = 0; s < 1u << 24; s++) if (__builtin_popcount(s) == 12) RK[s] = n++; REQ(n == 2704156, "wing sets"); }
  // LOWS and DP above are in my numbering; the pairing search runs in his numbering, so translate
  P iw; for (int i = 0; i < 24; i++) iw[HW[i]] = i; const u32 LM = LOWS; int DM[24]; memcpy(DM, DP, sizeof DM); u32 LH = ap(iw, LM); int DH[24]; for (int i = 0; i < 24; i++) DH[i] = iw[DM[HW[i]]];
  FILE* fb = fopen((pre + ".bits").c_str(), "rb"); vector<u64> B(2704156 / 64 + 1), B2; long nc = 0, nr = 0, np = 0, minr = 9999; size_t cid; u32 a, a1, b, par0; size_t nw; mt19937 rg(5); double tn = 0; u64 mxn = 0;
  while (fscanf(f, "%3s", tg) == 1) {
    if (*tg == 'C') { REQ(fscanf(f, "%zu %u %u %u %u %zu", &cid, &a, &a1, &b, &par0, &nw) == 6, "C line"); REQ(fread(B.data(), 8, B.size(), fb) == B.size(), "bits"); U = B.data(); LOWS = LH; memcpy(DP, DH, sizeof DP);
      bool x = badPairing(par0); if (x) { printf("class %zu: BAD PAIRING FOUND\n", cid); return 1; } nc++; tn += nodes; mxn = max(mxn, nodes);
      if (nc <= NP) { B2 = B; int o[24]; for (int i = 0; i < 24; i++) o[i] = i; shuffle(o, o + 24, rg); int s[12], t[12]; for (int i = 0; i < 12; i++) s[i] = min(o[2 * i], o[2 * i + 1]), t[i] = max(o[2 * i], o[2 * i + 1]); { int ix[12]; for (int i = 0; i < 12; i++) ix[i] = i; } int c = pairSign(s, t) ^ (int)par0; u32 s0 = 0; for (int q : s) s0 |= 1u << q; for (u32 k = 0; k < 4096; k++) if ((__builtin_popcount(k) & 1) == c) { u32 y = s0; for (int i = 0; i < 12; i++) if (k >> i & 1) y ^= 1u << s[i] | 1u << t[i]; B2[RK[y] >> 6] &= ~(1ull << (RK[y] & 63)); }
        U = B2.data(); REQ(badPairing(par0), "planted bad pairing not found"); np++; U = B.data(); }
      LOWS = LM; memcpy(DP, DM, sizeof DP); printf("class %zu ok, %llu nodes\n", cid, (unsigned long long)nodes);
    } else { REQ(*tg == 'R', "line"); int z, cnt, s[12], t[12]; u32 S; size_t k; REQ(fscanf(f, "%d %d", &z, &cnt) == 2, "R"); for (int i = 0; i < 12; i++) REQ(fscanf(f, "%d %d", s + i, t + i) == 2, "pairs"); REQ(fscanf(f, "%u %zu", &S, &k) == 2, "S"); vector<int> w(k); for (int& v : w) REQ(fscanf(f, "%d", &v) == 1, "word"); minr = min<long>(minr, cnt);
      // physical state: edge i has its low wing at the member of S; sign of that wing permutation must be the parity of the class
      u32 mS = ap(HW, S); int ls[12], lt[12]; for (int i = 0; i < 12; i++) { bool q = S >> s[i] & 1; REQ(q != (S >> t[i] & 1), "labelling splits every pair"); ls[i] = HW[q ? s[i] : t[i]]; lt[i] = HW[q ? t[i] : s[i]]; } REQ(pairSign(ls, lt) == (int)par0, "legal labelling");
      u32 A = ap(HX, a), A1 = ap(HX, a1), C = ap(HX, b); int p = par0; REQ(__builtin_popcount(A) == 8 && __builtin_popcount(A1) == 4 && __builtin_popcount(C) == 8 && (A1 & ~A) == 0 && !(A & C), "class"); for (int m : w) mS = ap(Mv[m].w, mS), A = ap(Mv[m].x, A), A1 = ap(Mv[m].x, A1), C = ap(Mv[m].x, C), p ^= sgn(Mv[m].w);
      bool ok = false; for (auto& r : R24) if (ap(r.x, A) == AX[2]) { St st = {ap(r.w, mS), ap(r.x, C), ap(r.x, A1), p}; int left = T - (int)k; vector<St> fw = {st}; unordered_set<u64> sf = {key(st)}; for (int d = 0; !ok; d++) { for (auto& q : fw) if (seen.count(key(q))) { ok = true; break; } if (ok || d == left - BD) break; grow(fw, sf); } break; } REQ(ok, "claimed route does not exist"); nr++; }
  }
  printf("RESULT: %ld certificates: own search finds no bad pairing (mean %.0f nodes, max %llu); %ld planted bad pairings found; %ld routes replayed within %d moves (fewest reached labellings seen %ld of 2048)\n", nc, tn / max(1l, nc), (unsigned long long)mxn, np, nr, T, minr);
}
