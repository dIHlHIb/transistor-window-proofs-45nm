# Sources and differences

This package uses the MIT-licensed
[transistor-window-proofs-45nm](https://github.com/dIHlHIb/transistor-window-proofs-45nm)
tree, including its Comparison.lean, review/finger.hpp, ranges.hpp,
errors.py, card reader and implicit transient code. These supply the
finite contact lemma, 1 µm device equations, interval arithmetic and
one point solver. The reader here only emits the private header. The
solver allows up to 14 dynamic nodes. Copyright and permission are in
[LICENSE](LICENSE).

Related selected-column work supplied the two-pin evaluation technique,
interval reductions, normalized scalar adapter and point challenge code.
They are adapted here to the published geometry. This package stands
alone given the stated external inputs. It imports no previous proof
decisions, hand-generated wall constants, simulation trace or window.
AI systems from two makers wrote and reviewed it. The review amended
README.md, REPRODUCE.md, this file and SHA256SUMS. A later mend reads one
more model value from the user's card instead of from the source. It
changed four program files and pinned digests, all listed in the
[erratum](ERRATUM.md). Decks, certificates, logs and results are unchanged.

## Required data

* Supply the [PTM HP 45 nm bulk model](https://mec.umn.edu/ptm/) locally
  under its own terms. The [CROW mirror](https://github.com/CMU-SAFARI/CROW/blob/master/SPICESim/PTM_transistors/HP/45nm_HP.pm)
  is identified in the [published provenance](https://github.com/dIHlHIb/transistor-window-proofs-45nm/blob/main/ORIGIN.md).
  The reference raw SHA-256 is
  `c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410`.
  Only the 96 ordered pairs with binary64 digest
  `5195855754712d5c41e39fcaeb9f3ef411c1b2d2fccbd6dd5df715be7bd06f1f`
  enter this law. The recorded runs used a pre-existing private header
  with the first 95 of them and had the last, cgidl, in the source. See
  the [erratum](ERRATUM.md). [identity.py](identity.py) pins its exact bytes.
  No raw model or extracted parameter table is distributed.
* The mathematical upstream is
  [sram-read-restore-cycle](https://github.com/dIHlHIb/sram-read-restore-cycle)
  at [these file identities](UPSTREAM.sha256). Only the optional second
  numerical solver and terminal challenge require its second/mos.hpp.
  [second.py](second.py) checks the hash and adapts its raw-card count
  test to the 130 named entries made from the comparison-law conventions
  and the same 96 pairs. The numerical solver has small cutoff and
  regularization differences. It supplies no interval inequality.

## Context

[Real-time MOS verification](https://cecs.uci.edu/~papers/compendium94-03/papers/1995/edt95/pdffiles/07a_1.pdf)
already used transistor-level timing constraints. Continuous reachability
and propagation by faces have substantial precedent. See Yan and
Greenstreet's [high-speed toggle](https://doi.org/10.1109/FMCAD.2007.4402001)
and [arbiter verification](https://www.researchgate.net/publication/220884334_Verifying_an_Arbiter_Circuit)
with Coho. The former encloses simulated device currents between linear
envelopes. The latter describes a current-source model with constant
ground capacitances and projected reachable sets.
Bounds on MOS waveforms go back at least to Horowitz's 1984 thesis,
[Timing Models for MOS Circuits](https://www-vlsi.stanford.edu/people/alum/pdf/8401_Horowitz_TimingModels.pdf).
Fully automatic reachability from a circuit netlist is also established:
Lee, Althoff, Hoelldampf, Olbrich and Barke,
[Automated generation of hybrid system models](https://mediatum.ub.tum.de/doc/1280420/document.pdf)
(2015), with piecewise linear device models, and the 2020 DDECS paper
[Automatically Generated Nonlinear Analog Circuit Models Enclosing Variations](https://doi.org/10.1109/DDECS50862.2020.9095655),
which encloses parameter variations and modeling errors in intervals and
affine forms. Tarraf and Hedrich's
[automatic abstraction](https://www.em.cs.uni-frankfurt.de/fileadmin/em_files/Paper/2018/TaHe18a.pdf)
samples the state space at BSIM accuracy. Lahiouel, Aridhi, Zaki and Tahar,
[Exploiting Bounds Optimization for the Semi-formal Verification of Analog Circuits](https://doi.org/10.1016/j.vlsi.2017.06.008)
(2017), compute transient envelopes of automatically extracted models for
interval parameters, inputs and initial conditions. Only its abstract was
seen here. Tang's 2011 dissertation
[Uncertainty Propagation in Transistor-level Statistical Circuit Analysis](https://www2.eecs.berkeley.edu/Pubs/TechRpts/2011/EECS-2011-66.html)
runs a transistor-level simulator on interval values to obtain statistics.
Only its abstract was seen too. Neither automation from a netlist nor coverage of parameter
ranges is therefore new by itself.
[Switched charge comparison](https://github.com/dIHlHIb/switched-circuit-charge-comparison)
and the [five windows](https://github.com/dIHlHIb/transistor-window-proofs-45nm)
already use charge inequalities to infer timing. The selected-column
example used a specially chosen combination of charges. The contribution
tested here is automatic enumeration of small connected charge sums,
using adjacent sums at a common time to sharpen bounds on moving pins,
then automatic synthesis and separate checking of two-sided timing
paths under this nonlinear terminal law. This was a limited literature
search. No priority claim or head-to-head runtime comparison.
