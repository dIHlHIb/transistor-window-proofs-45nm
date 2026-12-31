# Input contract fixed before testing

All voltages are integer mV in the files. Time is ps, temperature °C,
shunts fF. Ground is 0. V is the common fixed rail. Each input starts
at time zero and interpolates linearly to the opposite rail in the
given time, then holds. Each node starts *inward* from its named rail by
the given interval, with a constant shunt in the last interval. All
intervals are closed, independent except for named connections. The
temperature is fixed. Add a separate constant gate offset between minus
and plus the stated magnitude to each finger, including rail ties.
The mos fields are polarity, drain, gate, source and number of parallel
1 µm by 45 nm fingers. Bodies go to ground for n and V for p. The read
has six switches with finger counts as shown. Both precharged lines are
released at zero. No extra noise or clamp. Every query in a file must
hold strictly throughout its closed window. See DESIGN.md for kill criteria.
