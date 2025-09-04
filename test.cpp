// test.cpp
#include <iostream>
#include <cassert>
#include "prime.hpp"

// Reference prime
static bool isPrimeRef(int n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if ((n & 1) == 0) return false;
    for (int d = 3; 1LL * d * d <= n; d += 2) {
        if (n % d == 0) return false;
    }
    return true;
}

int main() {
    // Known primes
    const int primes[] = {2,3,5,7,11,13,17,19,23,29,31,97,101,997};
    const int Np = sizeof(primes)/sizeof(primes[0]);
    for (int i = 0; i < Np; i++) {
        int p = primes[i];
        long long c1 = 0, c2 = 0;
        assert(isPrimeHalf(p, &c1)  == true);
        assert(isPrimeSqrt(p, &c2)  == true);
        assert(c1 >= 0 && c2 >= 0);
        assert(c2 <= c1);
    }

    // Known composites
    const int comps[] = {1,4,6,8,9,10,12,14,15,16,18,20,100,1024,999};
    const int Nc = sizeof(comps)/sizeof(comps[0]);
    for (int i = 0; i < Nc; i++) {
        int x = comps[i];
        long long c1 = 0, c2 = 0;
        bool ref = isPrimeRef(x);
        assert(isPrimeHalf(x, &c1)  == ref);
        assert(isPrimeSqrt(x, &c2)  == ref);
        assert(c1 >= 0 && c2 >= 0);
        assert(c2 <= c1);
    }

    // Consistency over a range using the reference function
    for (int x = 2; x <= 1000; x++) {
        bool ref = isPrimeRef(x);
        assert(isPrimeHalf(x, nullptr) == ref);
        assert(isPrimeSqrt(x, nullptr) == ref);
    }

    // Modulo-op totals
    long long half10k = countModOps(&isPrimeHalf, 2, 10000);
    long long sqrt10k = countModOps(&isPrimeSqrt, 2, 10000);
    assert(sqrt10k <= half10k);

    // Edge cases & modulo counts
    long long c;
    assert(isPrimeHalf(-5, &c) == false && c == 0);
    assert(isPrimeSqrt(-5, &c) == false && c == 0);
    assert(isPrimeHalf(0,  &c) == false && c == 0);
    assert(isPrimeSqrt(0,  &c) == false && c == 0);
    assert(isPrimeHalf(1,  &c) == false && c == 0);
    assert(isPrimeSqrt(1,  &c) == false && c == 0);
    assert(isPrimeHalf(2,  &c) == true  && c == 0);
    assert(isPrimeSqrt(2,  &c) == true  && c == 0);
    assert(isPrimeHalf(4,  &c) == false && c == 0);
    assert(isPrimeSqrt(4,  &c) == false && c == 0);

    std::cout << "All tests passed.\n";
    return 0;
}
