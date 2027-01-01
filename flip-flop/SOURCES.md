# Sources and scope

## Inputs and provenance

* dIHlHIb, [Transistor window proofs at 45 nm](https://github.com/dIHlHIb/transistor-window-proofs-45nm).
  This is the source of the first-contact argument and independent
  device evaluation. [Comparison.lean](Comparison.lean) and
  [device/](device/) use that work under its [MIT license](LICENSE).
  A concurrent unpublished study contributed variable-temperature
  reductions and paired currents. All reductions used here are included
  in [term.py](term.py) and [the interval notes](INTERVALS.md).
  No previous latch or timing guarantee is an input.
* dIHlHIb, [SRAM read and restore cycle](https://github.com/dIHlHIb/sram-read-restore-cycle),
  [comparison law](https://github.com/dIHlHIb/sram-read-restore-cycle/blob/main/PROOF.md)
  and [file manifest](https://github.com/dIHlHIb/sram-read-restore-cycle/blob/main/SHA256SUMS).
  [UPSTREAM.sha256](UPSTREAM.sha256) pins the law and the independent
  numerical implementation. Only the latter, `second/mos.hpp`, needs to
  be obtained for the optional numerical checks. The two device codes
  share a parameter selection, comparison defaults and the geometry
  given here. The implementations differ in cutoff handling, small regularizing terms and rounding of gate-leakage coefficients.
* The Berkeley [BSIM4 group and developers](https://www.bsim.berkeley.edu/models/bsim4/auth_bsim4/)
  provide the [compact model background](https://www.bsim.berkeley.edu/models/bsim4/).
  Supply the [PTM 45 nm high-performance bulk deck](https://mec.umn.edu/ptm/)
  separately under its terms. For PTM see Wei Zhao and Yu Cao,
  [New Generation of Predictive Technology Model for Sub-45 nm Early Design Exploration](https://doi.org/10.1109/TED.2006.884077),
  IEEE Transactions on Electron Devices 53(11), 2816–2823 (2006).
* The [reference deck file](https://github.com/CMU-SAFARI/CROW/blob/master/SPICESim/PTM_transistors/HP/45nm_HP.pm)
  is distributed in the CMU-SAFARI CROW repository. That project is
  described by Hasan Hassan, Minesh Patel, Jeremie S. Kim, A. Giray
  Yaglikci, Nandita Vijaykumar, Nika Mansouri Ghiasi, Saugata Ghose and
  Onur Mutlu, [CROW: A Low-Cost Substrate for Improving DRAM Performance, Energy Efficiency, and Reliability](https://www.pdl.cmu.edu/ftp/associated/19isca_crow_abs.shtml),
  ISCA 2019. This is file provenance. The CROW circuit and its results
  play no part in the proof.

The reference raw file digest reported upstream, also obtained on
independent replay here, is
`c9ed2e513523c57a76912a35b2860cb85e4aaa3402b69757d84efa9cc2fb8410`.
The identity actually enforced by the reader is SHA-256
`0724eba9bb125061eeddb3f6b26936503b414cfd3d398d5330e643decc3d0f8b`
over 95 ordered names and pairs of binary64 values. The original
computation used those extracted inputs. Other fields need not agree.
The deck, extracted pairs and generated headers are excluded.

## Related work

* John Herbert, [Formal verification of basic memory devices](https://www.cl.cam.ac.uk/techreports/UCAM-CL-TR-124.html),
  Cambridge UCAM-CL-TR-124 (1988), derives memory behavior and timing
  from independent gate delays and assumptions on signals.
* Mark R. Greenstreet and Peter Cahoon,
  [How Fast Will the Flip Flop?](https://www.cs.ubc.ca/tr/1994/tr-94-22),
  UBC TR-94-22 (1994), use dynamical systems to investigate clock-rate
  limits of a nine-transistor toggle. Continuous transistor-level
  analysis of sequential timing has a substantial history.
* Chao Yan and Mark R. Greenstreet,
  [Circuit Level Verification of a High-Speed Toggle](https://doi.org/10.1109/FAMCAD.2007.39),
  FMCAD 2007, 199–206, verify a transistor-level toggle flip-flop of
  Yuan and Svensson by reachability analysis of nonlinear circuit
  equations with the Coho tool.
* Chao Yan, [Projectagon-Based Reachability Analysis for Circuit-Level Formal Verification](https://doi.org/10.14288/1.0052102),
  PhD thesis, University of British Columbia (2011), extends that method
  and verifies a toggle, a flip-flop, an arbiter and a ring oscillator.
  These are the closest predecessors known to us. Machine-supported
  proofs about transistor-level flip-flops are therefore not new. We
  consulted the abstracts and make no comparison of timing results.
* Emre Salman, Ali Dasdan, Feroze Taraporevala, Kayhan Küçükçakar and
  Eby G. Friedman, [Exploiting Setup–Hold-Time Interdependence in Static Timing Analysis](https://hajim.rochester.edu/ece/sites/friedman/papers/TCAD_07.pdf),
  IEEE TCAD 26(6), 1114–1125 (2007), characterize several valid
  constraint pairs and exploit the tradeoff in timing analysis.
* Shweta Srivastava and Jaijeet Roychowdhury,
  [Independent and Interdependent Latch Setup/Hold Time Characterization via Newton–Raphson Solution and Euler Curve Tracking of State-Transition Equations](https://jaijeet.github.io/research/PDFs/2008-05-TCAD-Srivastava-Roychowdhury-latch-setuphold.pdf),
  IEEE TCAD 27(5), 817–830 (2008), solve state-transition equations and trace
  contours of constant clock-to-Q delay.
* Safar Hatami, Hamed Abrishami and Massoud Pedram,
  [Statistical Timing Analysis of Flip-flops Considering Codependent Setup and Hold Times](https://mpedram.com/Papers/stat-CSHT-characterization-glsvlsi08.pdf),
  GLSVLSI 2008, 101–106, consider process variation and statistical dependence
  in setup and hold contours. The present box assigns no probabilities.
* David Money Harris,
  [Sequential Element Timing Parameter Definition Considering Clock Uncertainty](https://pages.hmc.edu/harris/research/tvlsi15-sequential.pdf),
  IEEE TVLSI 23(11), 2705–2708 (2015), examines how the choice of timing definitions
  affects overhead under clock uncertainty. Our clock is prescribed.
* Grace Li Zhang, Bing Li and Ulf Schlichtmann,
  [PieceTimer: A Holistic Timing Analysis Framework Considering Setup/Hold Time Interdependency Using a Piecewise Model](https://doi.org/10.1145/2966986.2967064),
  ICCAD 2016 ([open manuscript](https://arxiv.org/abs/1705.04993)),
  model the joint delay surface, including a simulated 45 nm example.
  Independent one-axis optima do not establish a joint timing triple.
* The Nangate Open Cell Library [DFF_X1 databook, fast-fast corner](https://www.cs.upc.edu/~jpetit/CellRouting/nangate/Front_End/Doc/Databook/Cells/DFF_X1_NangateOpenCellLibrary_fast_fast.html)
  illustrates 50% propagation measurements, load and transition tables,
  separate constraints and minimum pulse widths. It is an example of
  reporting conventions, with a different cell and conditions.

The transmission-gate structure, timing tradeoffs and search for
failing pulses are established ideas. The result here is one sufficient
joint capture condition for the stated cell and law. It covers 22
simultaneous gate uncertainties, continuous off-window data and a
continuous output interval. The argument uses paired charges across
three switches, unequal-load scaling, fixed shift corrections to
overlap charge and simultaneous charge and voltage comparisons.
No priority, optimality, process calibration or production qualification
is claimed. The software and analysis were generated and checked using
AI systems. There has been no independent human expert review.
