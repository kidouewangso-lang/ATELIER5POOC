// EXERCICE5.CPP
#include <iostream>
#include <complex>

template<typename T>
T carre(const T& x) {
    return x * x;
}

int main() {
    int i = 5;
    double d = 3.14;
    long long ll = 123456789LL;
    std::complex<double> c(2.0, 3.0);

    std::cout << "carre(int) = " << carre(i) << '\n';
    std::cout << "carre(double) = " << carre(d) << '\n';
    std::cout << "carre(long long) = " << carre(ll) << '\n';
    std::cout << "carre(complex) = " << carre(c) << '\n';

    return 0;
}