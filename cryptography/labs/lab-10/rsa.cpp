#include <iostream>
using namespace std;

// A small RSA demonstration for the lab, using integer messages.
bool isPrime(long long number) {
    if (number < 2)
        return false;
    for (long long i = 2; i * i <= number; i++) {
        if (number % i == 0)
            return false;
    }
    return true;
}

long long gcd(long long a, long long b) {
    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

// Calculate (base ^ exponent) % modulus by repeated squaring.
long long powerMod(long long base, long long exponent, long long modulus) {
    long long result = 1;
    while (exponent > 0) {
        if (exponent % 2 == 1)
            result = (result * base) % modulus;
        base = (base * base) % modulus;
        exponent /= 2;
    }
    return result;
}

int main() {
    long long p, q, message;
    cout << "Enter two different prime numbers (3-1000): ";
    if (!(cin >> p >> q) || p < 3 || p > 1000 || q < 3 || q > 1000 ||
        p == q || !isPrime(p) || !isPrime(q)) {
        cout << "Invalid prime numbers.\n";
        return 1;
    }

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);

    // Choose e so that it has no common factor with phi except 1.
    long long e = 2;
    while (gcd(e, phi) != 1)
        e++;

    // Find d such that (e * d) % phi equals 1.
    long long d = 1;
    while ((e * d) % phi != 1)
        d++;

    cout << "Public key (e, n): (" << e << ", " << n << ")\n";
    cout << "Private key (d, n): (" << d << ", " << n << ")\n";
    cout << "Enter an integer message (0-" << n - 1 << "): ";
    if (!(cin >> message) || message < 0 || message >= n) {
        cout << "Invalid message.\n";
        return 1;
    }

    long long encrypted = powerMod(message, e, n);
    long long decrypted = powerMod(encrypted, d, n);

    cout << "Encrypted message: " << encrypted << '\n';
    cout << "Decrypted message: " << decrypted << '\n';
    return 0;
}
