# Paper: Open questions in the papers of R. L. Graham: new values, answers and some corrections

Files: `paper.tex`, `paper.pdf`. Code: `../code/`.

## Sources
- Graham's papers were taken from his UCSD publication page, https://mathweb.ucsd.edu/~ronspubs/. The per-file URLs are in `brain/corpus/ucsd_urls.json`, the extracted texts in `brain/corpus/text/`.
- The 16 items, by ledger row and corpus id:
  - #91: Alavi–Chartrand–Chung–Erdős–Graham–Oellermann, *Highly irregular graphs*, J. Graph Theory 11 (1987) (`1987_03_highly_irregular`).
  - #141: Chung–Graham, *Dynamic location problems with limited look-ahead*, Theoret. Comput. Sci. 261 (2001), Table 1 (`2001_04_dynamic_location`).
  - #124: Chung–Graham–Taylor, *Graceful configurations in the plane*, Math. Mag. 66 (1993) (`1993_03_plane`).
  - #185: Butler–Mao–Graham, *How to play the majority game with a liar* (2010), quoted from the 2007 preprint in the corpus (`2010_04_liar`; conference version `2007_06_liars`).
  - #133: Burr–Erdős–Graham–Li, *Complete sequences of sets of integer powers*, Acta Arith. 77 (1996), p. 137 (`1996_05_integer_powers`).
  - #70: Chung–Graham–Cockayne–Miller, *On the minimum dominating pair number of a class of graphs*, Caribbean J. Math. 1 (1982) (`1982_08_dominating_pair`).
  - #123: Alon–Chung–Graham, *Routing permutations on graphs via matchings*, SIAM J. Discrete Math. 7 (1994) (`1994_04_routing`).
  - #34: Graham, *On primitive graphs and optimal vertex assignments* (1970) (`1970_04_primitive_graphs`), with Garey–Graham, *On cubical graphs*, JCT B 18 (1975) (`1975_01_cubical`).
  - #60: Graham, *On a Diophantine equation arising in graph theory*, Europ. J. Combin. 1 (1980) (`1980_09_diophantine`).
  - #24: Erdős–Graham–Montgomery–Rothschild–Spencer–Straus, *Euclidean Ramsey theorems II* (1973) (`1973_04_euclidean_ramsey_ii`).
  - #112: Chung–Graham, *Quasi-random set systems*, J. AMS 4 (1991), (10.1) and p. 185 (`1991_01_quasi_set`).
  - #151: Buhler–Graham, binomial drop polynomial note, JCT A 66 (1994) (`1994_02_poset`), and *Juggling patterns, passing, and posets* (2004) (`2004_05_juggling`).
  - #128: Chung–Graham, *On the cover polynomial of a digraph*, JCT B 65 (1995), §8(b) (`1995_04_cover_polynomial`).
  - #157: Graham–Lagarias–Mallows–Wilks–Yan, *Apollonian circle packings: number theory*, J. Number Theory 100 (2003), §8 Q.3 (`2003_02_appolonian`).
  - #35: Garey–Graham 1975, question (5) (`1975_01_cubical`).
  - #76: Graham, *Fault-free tilings of rectangles*, in *The Mathematical Gardner* (1981) (`1981_01_fault_free_tilings`).
- Other works the arguments use, as cited in the notes: Erdős 1959 high-girth graphs (#34); Feghali–Lucke–Paulusma–Ries, arXiv:2212.12317 (#34); Goldman–Joichi–White 1978 (#128, #151); Duke 1988 and Sarnak's 2007 letter to Lagarias (#157); Li–Lu–Yang, SIAM J. Discrete Math. 24 (2010) (#123).
- Markdown masters: `brain/writing/02a-note.md` (Part A: #91, #141, #124, #185, #133, #70, #123) and `brain/writing/02b-note.md` (Part B: #34, #60, #24, #112, #151, #128, #157, #35, #76). Both follow `brain/writing/NOTE_BRIEF.md`.
- Ledger: the 16 rows above in `brain/zk/_log/FINDINGS.md`, and its section "Writing-phase corrections".
- Verification runs: V-01 (#34, #60, #24), V-03 (#91, #123, #124), V-04 (#112), V-05 (#128, #133), V-06 (#141, #157), V-07 (#151, #185), V-09 (#35, #76), V-10 (#70), all in `brain/zk/_verify/`.
- Literature checks: L-01 (#91, #34, #60, #24, #112), L-02 (#124, #128, #133, #141, #151, #185, #157, #70), L-03 (#123, #35, #76), in `brain/zk/_lit/`.

## Additions not in the notes
Each item was re-derived once more with fresh code for this note: one stdlib script per item in `brain/writing/code/`. Beyond the V- and L-files:
- #91: a written potential certificate at K=9 (V-03 used K=10 and 12), checked in exact arithmetic; a second, λ-free check by exact branch DP for all highly irregular trees with n ≤ 60; an explicit family T_m with n = 254m+100 built from a gadget table, checked by exact MIS for m ≤ 40.
- #141: both cycle models (ALL and REACH) run for (0,4); an explicit optimal strategy and a hand-checkable periodic sequence (0001101) with ratio 5/3; an exactness bound (5/3 − 1/481).
- #124: a hand proof of Proposition 3′ (the sum identity fails exactly for n ≡ 13 mod 16). V-03 had checked this only numerically, for r ≤ 3000.
- #185: part (a), `q*` = 2t+1 for n = 3, is now proved for every t; V-07 had checked t = 1, 2. The note also explains where the printed lower-bound proof fails.
- #133: 112 and 17 certified to 10^10000 with a sweep lemma; V-05 and the ledger row say 10^6. 79 is proved by a δ-argument.
- #70: the probabilistic step was corrected from "with high probability" to "with positive probability" (ledger, writing-phase corrections). Erratum (d) gives a 15-edge completion of the printed graph F.
- #123: explicit permutations needing 7 steps on the two n = 6 trees.
- #34: the 17- and 18-vertex census was re-run for the note (about 5 min and 33 min).
- #60: the paper's gloss "non-trivial (i.e. `a<b`)" is read as m ≠ n, with the reason given. V-01's typo A = 351 is corrected to 577.
- #151: the check was widened to 315 cases (V-07: 160). The note found a misprint on p. 114 of the 2004 chapter, C(b+k,k) for C(b+k,n).
- #128: a different board normalisation from V-05's. V-05's prose description of the three graphs is garbled; its edge sets are correct.
- #157: all counts are one higher than in V-06 and the ledger (866,124 at T = 12800), because the root quadruple (0,0,1,1) is included under Def. 3.2. The constant is unchanged and is now computed to 9 digits by Gauss–Legendre integration in two frames.
- #35: a hand proof that G13 is not cubical, and explicit embeddings of every G13 − e in Q(4) or Q(5). V-09 had a computer search only.
- #76: the stretch inequality checked for sides below 80 (V-09: below 60).
- Left out: the V-06 values ρ(4,0) = 3 and ρ(0,5) = 3/2 are reported but not re-derived. The #142 and #199 connections stay in the self-precedent essay, not here.

## Checks
- Every script is stdlib Python, prints a `PASS` line, exits 0 and has a `--quick` mode under 60 s. Every `--quick` run was carried out. Times are from a laptop with CPython 3.14.
- Scripts and run modes (quick / full):
  - #91 `91-highly-irregular-trees.py`: 1.1 s / 6.8 s.
  - #141 `141-dynamic-location-rho04.py`: 15 s (entries with u+w ≤ 2, (0,3), (1,2), then (0,4)) / 77 s (all u+w ≤ 3 and u+w = 4).
  - #124 `124-graceful-configurations.py`: 1 s without C9 / 145 s. Node counts agree with V-03 (121,791 for C7; 10,380,388 for C9).
  - #185 `185-liar-majority-odd-n.py`: 0.1 s. Exhaustive over all 2002 five-edge multigraphs for n = 5.
  - #133 `133-sums-of-distinct-powers.py`: 0.05 s to 10^60 / 0.6 s to 10^10000.
  - #70 `70-dominating-pair.py`: 3.3 s / 23 s.
  - #123 `123-routing-trees.py`: 0.8 s (n ≤ 7) / 22 s (n ≤ 8 and Q3).
  - #34 `34-primitive-girth.py`: 1.4 s; `--census` (needs `cc`, about 5 min, 17 vertices) and `--census18` (33 min). The archive bundles the C enumerator as `34-primitive-girth-census.c`.
  - #60 `60-double-stars.py`: 0.2 s (b ≤ 10^9) / 3 s (b ≤ 10^12).
  - #24 `24-simplicial-lattice.py`: 0.6 s. #112 `112-tournament-deviation.py`: 0.1 s / 2.5 s. #151 `151-poset-juggling.py`: 0.1 s / 1 s. #128 `128-drop-polynomials.py`: 4 s.
  - #157 `157-apollonian-roots.py`: 4 s (T ≤ 3200) / 25 s (T ≤ 12800).
  - #35 `35-critical-cubical.py`: 0.4 s / about 2.5 min. #76 `76-fault-free-tilings.py`: 0.4 s / 2 s; `--search` about 3.5 min.
- `archive/README.md` reports that all 22 scripts of the project were run in `--quick` mode from their archive copies and all printed `PASS`.
- Page images versus text: 02b records page-image checks for the quoted statements of B.1–B.9 (for #157 the signs of Theorem 4.1 come from the image; the OCR drops them). In Part A, page images are recorded in V-06 (#141, p. 215), V-07 (#185, pp. 12–13), V-05 (#133, p. 137) and V-10 (#70). V-03 lists page images only for other papers, so the #91, #123 and #124 quotations seem to rest on the text layer. This is not certain.
- Not checked, or still open:
  - #185: the journal is Discrete Math. 310 (2010), no. 3, 622–629, doi:10.1016/j.disc.2009.05.011 (Crossref, checked 2026-12-21; the catalog's "Discrete Applied Math" was corrected). Theorem 6 has that number in the 2007 preprint and in the AAIM 2007 version; the published journal version was not accessible, so its numbering is unchecked.
  - #133: 112 and 17 are certified only to 10^10000. The general case needs a diophantine argument.
  - #70: the 15-edge completion of F is a guess at what the authors intended.
  - #141: ρ(4,0) = 3 and ρ(0,5) = 3/2 are now re-derived in both cycle models by `--slow` (about 15 min; 2026-12-21). The result depends on the model, though the model reproduces all nine printed entries with u+w ≤ 3.
  - #76: settled for k = 3 on 2026-12-21: a depth-first search tiles all nine minimal rectangles. k ≥ 4 is not computed.
  - #157: the asymptotic rests on the equidistribution theorem (Sarnak 2007, via Duke), not on a proof of ours.
  - #34: resolved 2026-12-21. The note is right: the 18-vertex search extends the 2,507,031 connected CD girth-≥6 graphs on 17 vertices (239,948,800 candidates). 14,303,312 is the number of such graphs on 18 vertices, which V-01 had quoted as the base count; V-01 is corrected.
  - The ledger rows #157 (866,123) and #133 (10^6) are not yet updated to the note's values (`brain/writing/PREPUB_TODO.md`).
  - Of the 32 non-Graham bibliography entries marked TODO, all but two were completed from Crossref, DataCite, arXiv or publisher pages on 2026-12-21; `montelius-2019` (journal version unconfirmed) and `golomb-jewett` (no published source found) stay TODO. An arXiv endorser and the repository URL are still missing.
  - No peer review. All checks are automated passes and scripts.

## Prior-work search
Searches used web search, arXiv, OpenAlex and Semantic Scholar citing-work lists, OEIS and full-text grep of fetched PDFs. "Not found" is not "new".
- #91 (L-01): all 99 citing records read; searches for "79/127" and "12n/19". NOT-FOUND, high.
- #141 (L-02): two citing works (Wildstrom 2010, Neglia et al. 2021); Fan Chung's author-hosted PDF prints the same 3/2. NOT-FOUND, high.
- #124 (L-02): OpenAlex records 0 citations; Gallian's 2024 survey does not cite the paper. NOT-FOUND, high.
- #185 (L-02): two citing works (Borzyszkowski 2014, Gerbner–Vizer 2018), neither with lies. NOT-FOUND, medium-high.
- #133 (L-02): Erdős Problem #124 page and thread, the formal-conjectures Lean file, OEIS, preprints (Fan 2026, van Doorn 2026, Conlon–Fox–Pham 2021). NOT-FOUND, medium-high.
- #70 (L-02): 0 citations recorded; other "dominating pair" papers use the term differently. NOT-FOUND, medium-high.
- #123 (L-03): PARTLY-KNOWN. rt(Q3) = 4 and the P4 case are in Li–Lu–Yang 2010. The two n = 6 trees were NOT-FOUND (medium); they also refute Li–Lu–Yang's "star or P4" restatement.
- #34 (L-01): PARTLY-KNOWN. Every girth follows from Feghali et al. 2023, Lemma 5, which does not mention question 5. The explicit 24- and 76-vertex graphs and the bound 19 ≤ min ≤ 24 were NOT-FOUND, medium.
- #60 (L-01): Brouwer's integral-trees page and paper, OEIS. NOT-FOUND, medium.
- #24 (L-01): the ℓ3 Euclidean Ramsey literature, which treats 2-colourings, not densities. NOT-FOUND, medium.
- #112 (L-01): even-cycle and tournament papers. NOT-FOUND, medium; possibly folklore. Flag-algebra work was not checked exhaustively.
- #151 (L-02): 15 citing works of the 1994 note. NOT-FOUND, medium. The Bass–Butler 2024 chapter could not be read.
- #128 (L-02): Chow's thesis and 68 citing papers by title. NOT-FOUND, medium. Full texts of 1978–2000 rook-theory papers were not all available.
- #157 (L-02): PARTLY-KNOWN. Sarnak's 2007 letter gives the asymptotic form without a number. The constant, the primitive/all distinction and the counts were NOT-FOUND (medium). L-02 also notes a probable factor-2 slip in the letter's display.
- #35 (L-03): 36 citing papers and Stout's 1988 survey. NOT-FOUND, low-medium. Havel 1976 could not be obtained and might pre-empt the result.
- #76 (L-03): Montelius, Dettling–Goetzinger (full text unreachable). NOT-FOUND, medium.
- Access: L-03 reports that erdosproblems.com returned 403 and that ScienceDirect full texts were unreachable. L-02, however, reports reading the erdosproblems.com page and thread for problem #124. All searches are dated 21 December 2026 and must be repeated before publication.
