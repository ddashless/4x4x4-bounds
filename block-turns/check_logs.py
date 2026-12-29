# Checks that every one of the 145,185 left-over classes has a certificate and passed the separate check. It does not repeat the search. Run from this folder.
import glob,lzma,os,re
N=145185
assert os.path.getsize('unc14s.raw')==16*N and 'UNCOVERED BTM stages 1+2 <= 14: %d classes'%N in open('logs/scan14.log').read()
seen=set()
for f in glob.glob('certificates/*.txt.xz'):
    for l in lzma.open(f,'rt'):
        w=l.split(None,2); assert w[1]=='CERT' and int(w[0]) not in seen; seen.add(int(w[0]))
assert seen==set(range(N)); print(N,'classes left over by the scan, each with one certificate')
R=re.findall(r'^p(\d+) RESULT: (\d+) certificates: own search finds no bad pairing .*?; (\d+) planted bad pairings found; (\d+) routes replayed within 14 moves',open('logs/full_recheck_results.txt').read(),re.M)
assert [int(r[0]) for r in R]==list(range(291)) and sum(int(r[1]) for r in R)==N and sum(int(r[2]) for r in R)==291 and sum(int(r[3]) for r in R)==2*N
print('separate check: all',N,'passed, 291 planted bad pairings found,',2*N,'routes replayed')
t=open('logs/ms3_pairing14.log').read(); assert 'maximum depth D = 14.' in t and '28165294080000 states reached, 28165294080000 expected: complete' in t
print('pairing: maximum 14; 14 + 14 + 20 =',14+14+20)
