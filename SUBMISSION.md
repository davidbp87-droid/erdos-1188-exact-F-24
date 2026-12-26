# Submission — Erdős problem #1188

Exact small values of F(x), the number of minimal distinct covering
systems with moduli in [2,x] (residues counted): F(x)=0 for x<12,
F(x)=24 for 12<=x<=23, F(24)=216 (max classes 5, resp. 6). Method:
DLX enumeration with private-residue pruning, restricted to
sqrt(x)-smooth moduli by Martins' smoothness lemma (dependence
declared; Martins Zenodo 10.5281/zenodo.23427851, erdosproblemaday
VERIFIED review 2 Nov 2026). For x<=12 an unrestricted DLX enumeration
(period lcm(2..x)) independently gives F(10)=F(11)=0, F(12)=24.
All 216 systems at x=24 are listed and machine-checked (cover,
minimality, distinctness), with an independent Python recount and
negative controls. The asymptotic estimate is Martins' (Dec-2026
constant claim declared); no complete-solution or priority claim.
Novelty searches 2026-12-26: OEIS, Zenodo/DataCite, erdosproblemaday
Dec-2026 — no exact small-value table located.

## Authorship and disclosure

- Submitted by: David Balsa <davidbp87@gmail.com>
- Consent to publish: yes.
- AI disclosure: this work was carried out with Muse (Meta) Spark 1.3.
  David Balsa authorized the work and did not personally check the mathematics.
- Peer review: none. This is an unrefereed computational partial result;
  it does not claim a complete solution of the problem or any prize.

Repository: https://github.com/davidbp87-droid/erdos-1188-exact-F-24
