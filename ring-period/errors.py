"""Rational inequalities for the padding and series estimates in ARITHMETIC.md."""
from fractions import Fraction as F
from math import factorial
def check(p):
    if not p:raise ArithmeticError()
u=F(1,2**53)
# Margin for both endpoint operations, even with a downward rounding of pad.
check(8*u*(1-u)**3>4*u)
check(F('1e-280')>100*F(1,2**1022))
# exp(x/4096), 12 Horner stages, 12 squarings.
check(F(400,4096)<F(1,10))
z=F(1,10)
check(1+2*z+12*u<2)
e0=12*u/(1-z)+2*z**13/factorial(13)+F('1e-290')
check(1-z>F(8,10))
relative=e0/(1-z)
total=4096*relative+4095*u+4*u
check(total/(1-total)<F('2e-11'))
# odd(z) and ln(2). Atanh truncation divided by 2|z|.
def loss(z,k):return z**(k+1)/((k+2)*(1-z*z))
third=F(1,3)
two=2*sum(third**i/i for i in range(1,79,2))
check(abs(F(float(.6931471805599453))-two)+2*third*loss(third,77)<u)
fifth=F(1,5)
check(1+2*fifth**2+16*u<2)
# Horner, coefficient rounding, argument and final multiplication.
err=16*u/(1-fifth**2)+loss(fifth,35)+16*u
check(err<F('1e-13'))
check(1076*(u+2*u)+err+1024*u<F('1e-12'))
check(F(6,100)**21/21<F('1e-25'))
print('Rational error budgets checked')
