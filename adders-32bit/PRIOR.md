# Starting points and scope

* Robert B. Hitchcock Sr., Gordon L. Smith and David D. Cheng,
  [Timing Analysis of Computer Hardware](https://doi.org/10.1147/rd.261.0100),
  IBM Journal of Research and Development 26 (1982), and Robert B. Hitchcock Sr.,
  [Timing Verification and the Timing Analysis Program](https://www.cs.york.ac.uk/rts/docs/DAC-1964-2005/PAPERS/1982/DAC82_594.PDF),
  DAC 1982. Propagating extrema of arrivals avoids enumerating data vectors.
  [Synopsys's overview of STA](https://www.synopsys.com/glossary/what-is-static-timing-analysis.html)
  describes library delay as a function of load and transition time.
* Jin-Fuw Lee, D. L. Ostapko, Jeffery Soreff and C. K. Wong,
  [On the Signal Bounding Problem in Timing Analysis](https://www.cs.york.ac.uk/rts/docs/SIGDA-Compendium-1994-2004/papers/2001/iccad01/pdffiles/08d_2.pdf),
  ICCAD 2001, examine why attaching the slew of the latest arrival
  to a merged signal can lose a timing bound. This motivates keeping
  separate maxima of arrival and slew in the table control here.
* Chirayu Amin, Chandramouli Kashyap, Noel Menezes, Kip Killpack and Eli Chiprout,
  [A Multi-port Current Source Model for Multiple-Input Switching Effects in CMOS Library Cells](https://static.aminer.org/pdf/PDF/000/131/223/a_multi_port_current_source_model_for_multiple_input_switching.pdf),
  DAC 2006, already explain the slow NAND with simultaneous rising inputs.
  They model both port charge and conduction. Jayashree Sridharan
  and Tom Chen, [Modeling Multiple Input Switching of CMOS Gates in DSM Technology Using HDMR](https://www.cecs.uci.edu/~papers/date08/PAPERS/2006/DATE06/PDFFILES/06B_1.PDF),
  DATE 2006, fit multi-input delay models and evaluate their error
  against simulation. See also Rajeshwary Tayade,
  Sani Nassif and Jacob Abraham,
  [Analytical Model for the Impact of Multiple Input Switching Noise on Timing](https://websrv.cecs.uci.edu/~papers/aspdac08/pdf/p514_6A-6.pdf),
  and Takayuki Fukuoka, Akira Tsuchiya and Hidetoshi Onodera,
  [Statistical Gate Delay Model for Multiple Input Switching](https://cecs.uci.edu/~papers/aspdac08/pdf/p286_4A-1.pdf),
  both ASP-DAC 2008. Both signs of error matter. A table with a single
  active pin can be optimistic on one event and pessimistic on another.
* Kenneth S. Stevens and Florentin Dartu,
  [Algorithms for MIS Vector Generation and Pruning](https://www.cecs.uci.edu/~papers/iccad06/papers/5D_2.pdf),
  ICCAD 2006, report delay increases of 25% and up to 70–80% over single
  switching, confirmed as a cause of silicon failures, and state that it is
  therefore difficult to claim that static timing always computes an upper
  bound. This is the practical finding of our table comparison, published
  twenty years earlier. Jim McCanny,
  [MISing In Signoff](https://semiengineering.com/mising-in-signoff),
  Semiconductor Engineering 2019, describes support in commercial timers.
* Pawan Kulshreshtha, Robert Palermo, Mohammad Mortazavi, Cyrus Bamji and
  Hakan Yalcin, [Transistor-Level Timing Analysis Using Embedded Simulation](https://researchr.org/publication/KulshreshthaPMBY00/bibtex),
  ICCAD 2000, and [US patent 7,647,220](https://patents.google.com/patent/US7647220),
  find each gate's worst delay with one embedded simulation under conditions
  "carefully" chosen to give a tight upper bound. The aim is close to ours,
  with a simulator in place of an enclosure.
* Jorge Rubinstein, Paul Penfield and Mark Horowitz,
  [Signal Delay in RC Tree Networks](https://caltechconf.library.caltech.edu/237),
  IEEE Transactions on CAD 2 (1983), after a 1981 conference version, prove upper and lower
  waveform and delay bounds for linear models of MOS interconnect.
* J. Frößl and Th. Kropf,
  [Verifying Real-Time Properties of MOS-Transistor Circuits](https://cecs.uci.edu/~papers/compendium94-03/papers/1995/edt95/pdffiles/07a_1.pdf),
  ED&TC 1995, use a formal extracted behavioral timing model. Clayton B.
  McDonald and Randal E. Bryant,
  [CMOS Circuit Verification with Symbolic Switch-Level Timing Simulation](https://www.cs.cmu.edu/~bryant/pubdir/tcad01.pdf),
  handle data-dependent Elmore timing symbolically. All-pattern timing
  and timing-aware functional verification both have a long history.
* Mark Alan Horowitz, [Timing Models for MOS Circuits](https://vlsiweb.stanford.edu/people/alum/pdf/8401_Horowitz_TimingModels.pdf),
  Stanford, 1984, bounds nonlinear waveforms with internal voltages and
  charge. Mark R. Greenstreet and Ian Mitchell,
  [Reachability Analysis Using Polygonal Projections](https://www.cs.ubc.ca/~mrg/mypapers/hs99.pdf),
  HSCC 1999, propagate reachable sets by bounding motion on faces.
  Chao Yan and Mark Greenstreet,
  [Verifying an Arbiter Circuit](https://doi.org/10.1109/FMCAD.2008.ECP.11),
  FMCAD 2008, apply Coho to circuit verification. See also their
  [Faster Projection Based Methods for Circuit Level Verification](https://www.aspdac.com/aspdac2008/Archive_Folder/5A_Slides/5A-3.pdf),
  ASP-DAC 2008, on continuous transistor-level models with
  overapproximated reachable sets.
* dIHlHIb, [certified-path-delay](https://github.com/dIHlHIb/certified-path-delay)
  and [path-delay-prover](https://github.com/dIHlHIb/path-delay-prover),
  study first passage on sensitized paths. The
  [45 nm comparison law](https://github.com/dIHlHIb/transistor-window-proofs-45nm)
  and two companion cell packages by AI systems
  supply the terminal kernel, the direct interval grid technique, simultaneous
  moving charge inequalities, charge sums on a stack, and the idea of
  bounding all receiver voltages to validate a chain with load feedback.
  See [the source note](MODEL.md) for reuse and assumptions.

The test here combines a numerical separation on a reachable adder pin
with data-independent, repeated waveform contracts for an entire arithmetic
network under the same law. Neither the multiple-input effect nor timing
analysis without vector enumeration is new. This is a limited search.
No priority claim.
