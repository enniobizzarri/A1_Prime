//prime.cpp
​
#include "prime.hpp"
#include <cmath>

// TODO: Implement isPrimeHalf
bool isPrimeHalf(int n, long long* modOps) {
    // Your implementation here
    // Checks for divisibility up to n/2
    // return true if n is prime else return false
    // count modulo operations when modOps is not nullptr

    // Reset counter
    if (modOps) *modOps = 0;

    // Check small easy values
    if (n <= 1) return false;
    if (n <= 3) return true;
    if ((n & 1) == 0) return false;

    // Check odd divisors up to n/2
    const int limit = n / 2;
    for (int d = 3; d <= limit; d+=2){
        if (modOps) (*modOps)++;
        if (n % d == 0) return false;
    }
    return true;
}
​
// TODO: Implement isPrimeSqrt
bool isPrimeSqrt(int n, long long* modOps) {
    // Your implementation here
    //Checks for divisibility up to square root of n
    // return true if n is prime else return false
    // Remember to count modulo operations when modOps is not nullptr

    // Reset counter
    if (modOps) *modOps = 0;
    
    // Check small easy values
    if (n <= 1) return false;
    if (n <= 3) return true;
    if ((n & 1) == 0) return false;

    // Check odd divisors up to sqrt(n)
    const int limit = static_cast<int>(std::sqrt(static_cast<double>(n)));
    for (int d = 3; d <= limit; d+=2){
        if (modOps) (*modOps)++;
        if (n % d == 0) return false;
    }
    return true;
}
​
// TODO: Implement countModOps
long long countModOps(PrimeFn isPrime, int lo, int hi) {
    // Your implementation here
    // This should call the provided isPrime function for each number in range [lo, hi]
    // and return the total number of modulo operations performed

    long long total = 0;
    for (int x = lo; x <= hi; ++x) {
        long long c = 0;
        isPrime(x, &c);
        total += c;
    }
    return total;
}