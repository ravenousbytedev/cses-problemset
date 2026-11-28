#include <ios>
#include <iostream>
#include <string>

constexpr unsigned long long mod = 1e9 + 7;

unsigned long long pow(unsigned long long x, unsigned long long n) {
    if (n == 0) {
        return 1;
    }
    x %= mod;
    unsigned long long y = pow(x, n / 2);
    y = y * y % mod;
    if (n % 2 == 1) {
        y = y * x % mod;
    }
    return y;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned long long n;
    std::cin >> n;
    std::string prefix;
    std::cin >> prefix;
    if (n % 2 == 1) {
        std::cout << "0\n";
        return 0;
    }
    n /= 2;
    unsigned long long open_pairs = 0, remaining_pairs = n;
    for (char ch : prefix) {
        if (
            (ch == '(' && open_pairs++ == remaining_pairs) ||
            (ch == ')' && open_pairs-- == 0)
        ) {
            std::cout << "0\n";
            return 0;
        } else if (ch == '(') {
            --n;
        } else if (ch == ')') {
            --remaining_pairs;
        }
    }
    unsigned long long fact1 = 1, fact2 = 1, fact3 = 1;
    for (unsigned long long i = 2; i <= 2 * n + open_pairs; ++i) {
        fact1 = fact1 * i % mod;
        if (i <= n) {
            fact2 = fact1;
        }
        if (i <= n + open_pairs) {
            fact3 = fact1;
        }
    }
    std::cout
        <<
            fact1 * (open_pairs + 1) % mod *
            pow(fact2, mod - 2) % mod *
            pow(fact3, mod - 2) % mod *
            pow(n + open_pairs + 1, mod - 2) % mod
        << '\n';
    return 0;
}
