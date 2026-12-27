# Erdős #1188 — exact F(x) for x<=24

## Problem and status

Erdős problem #1188: F(x) counts minimal distinct covering systems
(residue classes with distinct moduli in [2,x], covering Z, no proper
subsystem covering; residues are part of the data). Estimate F(x).
Martins (Zenodo 10.5281/zenodo.23427851, Oct 2026) proved
log F(x)=Theta(x log x); an erdosproblemaday review (VERIFIED,
2 Nov 2026) checked that claim, and a December 2026 claim sharpens
the constant to 1-log 2. This package computes exact small values
only; it does not claim a complete solution or any prize.

## Result

**F(x)=0 for x<12; F(x)=24 for 12<=x<=23; F(24)=216.**
The maximum number of classes is 5 for 12<=x<=23 and 6 at x=24.
All 216 systems at x=24 are listed in `data/systems24.txt`; the full
table x=2..24 is in `data/results.txt`.

## Method

DLX enumeration (`code/count_F_smooth.cpp`): branch on the least
uncovered residue modulo the period, with the standard partition of
branches by which class first covers it (avoiding duplicate systems),
pruning when a chosen class has lost all private residues (minimality
can never be recovered) and by density/coverage capacity.

The enumeration is restricted to moduli whose prime factors p satisfy
p^2<=x. This uses **Martins' smoothness lemma**: in a minimal distinct
covering system with moduli <=x, every modulus is sqrt(x)-smooth
(Martins, op. cit., local lemma and Corollary 1.4, as summarised in
the erdosproblemaday review of 2 Nov 2026: classes with p|n project
onto all of Z/p^e for the maximal p^e dividing a modulus, forcing at
least p multiples of p among the moduli, impossible for p>sqrt(x)).
For x<=24 the eligible moduli are subsets of
{2,3,4,6,8,9,12,16,18,24} and the period divides 144.

**Dependence declared:** values for x>=13 rely on Martins' lemma.
For x<=12 the result is also obtained with no smoothness restriction
by `code/count_F_direct.cpp` (all moduli 2..x, period lcm(2..x)):
F(10)=F(11)=0, F(12)=24, agreeing with the smooth enumeration
(`logs/direct.log`).

## Verification

`python3 code/verify.py` (stdlib only, package root): independent
Python DLX recounts F(12)=24 and F(24)=216 (eligible moduli); checks
all 216 listed systems (distinct moduli <=24, cover over period 144,
each class has a private residue, all distinct); negative controls
(tampered residue, dropped class, repeated modulus) must be rejected.
Reproduce: compile `code/count_F_smooth.cpp` and run for x=2..24
(systems at x=24 are written to stderr).

## Novelty check (2026-12-26, before computing)

Searches of OEIS (by description/values; no F(x) sequence/b-file/Links
located), Zenodo/DataCite (Martins' Oct-2026 preprint located; no
exact small-value table located), and erdosproblemaday December 2026
claims (Martins VERIFIED Nov 2026 and the Dec-2026 constant claim
declared above; no exact F(x) table located) found no published exact
values F(12)=24 / F(24)=216. Negative searches are not a priority
proof; Martins' tables may contain equivalent data.

## Reviewer note (2026-12-27)
Reviewer verdict VERIFIED (2026-12-27): the reviewer reports that the
values above do not in fact depend on Martins' preprint, via a short
classical argument (in the review) that for x<=24 every modulus in a
minimal distinct covering system divides 24, after which brute force
over the divisors of 24 gives the same counts. That argument is the
reviewer's and is not reproduced or independently verified in this
package; the dependence declared above remains the basis of the
enumeration as packaged.
