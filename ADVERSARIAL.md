# Adversarial self-audit — #1188

1. **Smoothness dependence.** For x>=13 the count is conditional on
   Martins' lemma as stated. If the lemma's exact form were weaker
   (e.g. only for the maximal modulus), F(13..24) could be larger.
   Mitigation: x<=12 is unconditional (direct enumeration), the lemma
   is cited precisely, and the dependence is declared in README and
   SUBMISSION. The eligible-modulus sets are printed in the table so a
   reviewer can see exactly what was enumerated.
2. **DLX duplicate/missing systems.** Branching on the least uncovered
   residue t: every cover has at least one class covering t; branch i
   includes the i-th such class and forbids the earlier ones, partitioning
   covers by their first (in the fixed option order) class covering t.
   Forbidding is per class (modulus,residue), not per modulus, so other
   residues of those moduli remain available. Private-residue pruning
   is safe: adding classes only shrinks private sets.
3. **Minimality = private residues.** A class can be deleted iff it has
   no private integer; checked over the full period.
4. **Counting convention.** Systems differing only by translation count
   separately (residues are data), matching F as defined by Martins.
   F(12)=24 includes all translates.
5. **Novelty.** Exact values may be implicit in Martins' work; no
   priority claim.
