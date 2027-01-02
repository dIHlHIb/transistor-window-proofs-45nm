# Sources and contribution

The search covered validated cycles, rigorous Poincaré sections,
contraction, circuit invariants, startup and frequency verification.
The following distinctions determine the scope of our claim.

* C. C. Lim, J. M. Pimbley, C. Schmeiser and D. W. Schwendeman,
  [Rotating Waves for Semiconductor Inverter Rings](https://doi.org/10.1137/0152037),
  SIAM J. Appl. Math. 52 (1992), 676–690. They establish periodic
  solutions in a simpler inverter model using monotone cyclic feedback
  theory. They also construct idealized rotating waves, analyze local
  bifurcation with symmetry and use numerical continuation. Both
  existence and rotating-wave structure in inverter rings have precedents.
* I. Vytyaz, D. C. Lee, P. K. Hanumolu, U. K. Moon and K. Mayaram,
  [Sensitivity Analysis for Oscillators](https://doi.org/10.1109/TCAD.2008.927731),
  IEEE TCAD 27 (2008), 1521–1534. Computing oscillator sensitivities
  is established practice. Here the two signs hold with interval bounds
  on an entire parameter rectangle.
* K. S. Kundert and I. Clifford,
  [Achieving Accurate Results with a Circuit Simulator](https://kenkundert.com/docs/eda%2Bt93-paper.pdf),
  §3.3.1, discuss truncation error in oscillation periods and the
  trapezoidal and Gear 2 methods. The contribution here is quantifying
  particular misses against a proved reference for the same equations.
* Tomasz Kapela, Daniel Wilczak and Piotr Zgliczyński,
  [Recent advances in rigorous computation of Poincaré maps](https://arxiv.org/abs/2104.08046).
  Rigorous maps and choosing sections and coordinates to reduce overestimation
  are established techniques.
* Zbigniew Galias and Warwick Tucker,
  [The Songling system has exactly four limit cycles](https://www.zet.agh.edu.pl/~galias/ps/amc2022.pdf),
  Applied Mathematics and Computation 415 (2022), 126691. Rigorous return
  maps can even establish a total cycle count for some systems.
* Zbigniew Galias,
  [Rigorous numerical study of the Colpitts oscillator with an exponential nonlinearity](https://www.zet.agh.edu.pl/~galias/ps/chaos2023caccepted.pdf).
  This is a particularly close precedent for the proof objective.
  It proves periodic attractors of an electronic oscillator by interval
  Newton, with a different circuit and nonlinearity.
* Chingyei Chung, Shou-Yen Chao and M. F. Lu,
  [Nonlinear Feedback System for an Inverter-Based Ring Oscillator](https://scispace.com/pdf/nonlinear-feedback-system-for-an-inverter-based-ring-3ghmdfoxxs.pdf).
  They study stability and frequency via a feedback approximation and
  describing functions for inverter rings.
* Jan Bouwe van den Berg and Elena Queirolo,
  [A general framework for validated continuation of periodic orbits in systems of polynomial ODEs](https://www.aimsciences.org/article/doi/10.3934/jcd.2021004).
  They validate branches via a parametrized Newton–Kantorovich argument.
* Ian R. Manchester and Jean-Jacques E. Slotine,
  [Transverse Contraction Criteria for Existence, Stability, and Robustness of a Limit Cycle](https://arxiv.org/abs/1209.4433).
  They obtain orbital stability using differential contraction transverse
  to the motion. Here a discrete section map contracts.
* Goran Frehse, Bruce H. Krogh and Rob A. Rutenbar,
  [Verifying Analog Oscillator Circuits Using Forward/Backward Abstraction Refinement](https://past.date-conference.com/proceedings-archive/2006/DATE06/PDFFILES/03B_1.PDF),
  DATE 2006. They verify cyclic invariants on a differential VCO model.
  They also obtain **sound bounds on the cycle time of an electronic
  oscillator**, 12.6 to 15.3 µs for a tunnel-diode circuit with a bounded
  uncertain input voltage, using a timer automaton in §5. Guaranteed period
  bounds for circuits therefore have a precedent. Here the
  device law, the much narrower bracket and the fixed-point argument differ.
  They also use a cross-section for successive reachability refinement.
  [Authors’ copy](https://users.ece.cmu.edu/~krogh/papers/FKR06.pdf).
* Goran Frehse, Bruce H. Krogh, Rob A. Rutenbar and Oded Maler,
  [Time Domain Verification of Oscillator Circuit Properties](https://doi.org/10.1016/j.entcs.2006.02.019),
  ENTCS, 2006. Monitor automata express oscillator timing properties
  such as jitter for a reachability tool. We read only the abstract.
* Xiaoqing Ge, Murat Arcak and Khaled N. Salama,
  [Nonlinear Analysis of Ring Oscillator Circuits](https://doi.org/10.1109/ACC.2010.5531471),
  ACC 2010. They give stability and synchronization conditions for ring
  oscillators from their cyclic structure. We read only the abstract.
* Mohamed H. Zaki, Ian M. Mitchell and Mark R. Greenstreet,
  [DC Operating Point Analysis – A Formal Approach](https://www.cs.ubc.ca/~mitchell/Class/CS513.2009W1/Handouts/zaki_fac_09.pdf).
  They include equilibrium classification for an odd ring. Excluding a
  stable equilibrium alone does not determine a period.
* Chao Yan, Mark R. Greenstreet and Suwen Yang,
  [Verifying global start-up for a Möbius ring-oscillator](https://doi.org/10.1007/s10703-013-0204-6).
  Their differential ring and probability-one startup result address a
  much wider initial-state question than the local result here. Yan and Greenstreet’s
  [FMCAD 2012 treatment](https://www.cs.utexas.edu/~hunt/FMCAD/FMCAD12/fmcad2012.pdf#page=172)
  includes successive spoke crossings and a reachability enclosure of
  the limiting oscillation in a reduced model.
* Hafiz ul Asad and Kevin D. Jones,
  [Verifying Inevitability of Oscillation in Ring Oscillators Using the Deductive SOS-QE Approach](https://openaccess.city.ac.uk/id/eprint/15337/),
  IEEE Design & Test 33(5), 35–43 (2016). They use sums of squares and
  quantifier elimination to study startup.
* Hafiz ul Asad, Kevin D. Jones and Frederic Surre,
  [Verifying Robust Frequency Domain Properties of Non Linear Oscillators Using SMT](https://openaccess.city.ac.uk/id/eprint/3405/),
  DDECS 2014. They check bounded traces against a robust periodogram
  specification near a cycle.

**Specific contribution.** We found no prior certificate for this
transistor network with this charge model, a contracting section, bounds
on its least period and two partial derivatives on the same rectangle,
and a direct comparison of two charge stepping rules to those bounds.
The implementation uses a cyclic relabeling at every third of a period,
Taylor coefficients solved in voltage, and transport of both the
numerical error and the variational equation in total wire charge.
A single interval Jacobian construction covers both transports and
avoids second spatial derivatives of capacitances. The slope signs
reduce the range check to two small event calculations at opposite
corners. These are concrete results and implementation choices. We
make no claim of priority for the general methods, for proving a
ring oscillates, or for guaranteed bounds on a circuit’s period.

## Inputs and license

The supplied dIHlHIb projects
[path-delay-prover](https://github.com/dIHlHIb/path-delay-prover),
[certified-path-delay](https://github.com/dIHlHIb/certified-path-delay)
and [bsim4-path-delay](https://github.com/dIHlHIb/bsim4-path-delay)
give feed-forward timing examples, including coupled charges. Their
path bounds do not imply anything about returning to a section.
The target is the variable-temperature comparison law from the
supplied flip-flop model, based on
[sram-read-restore-cycle](https://github.com/dIHlHIb/sram-read-restore-cycle)
and [transistor-window-proofs-45nm](https://github.com/dIHlHIb/transistor-window-proofs-45nm).
Its MIT code supplies finger.hpp, ranges.hpp, errors.py and reader.py,
the geometry edits in pair.py and the basis for core.hpp. The original
read-cycle certificate and the flip-flop conclusion are not assumptions.

[PTM](https://mec.umn.edu/ptm/) 45 nm HP bulk values identify the
numerical problem. The [public copy of 45nm_HP.pm](https://github.com/CMU-SAFARI/CROW/blob/master/SPICESim/PTM_transistors/HP/45nm_HP.pm)
identifies the model family. The raw reader checks a digest over 95
field names and binary64 pairs. No deck or private generated header
is redistributed. Third-party models, articles and tools retain
their own terms.
