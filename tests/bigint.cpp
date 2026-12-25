// Compared with __int128, and with identities for numbers too large for it.
#include "../math/bigint.cpp"
#include "test.h"

string str(__int128 x) {
    if (x == 0) return "0";
    string s;
    bool neg = x < 0;
    for (; x; x /= 10) s += char('0' + abs((int)(x % 10)));
    if (neg) s += '-';
    return string(s.rbegin(), s.rend());
}
string str(const bigint &x) {
    stringstream ss;
    ss << x;
    return ss.str();
}
string digits(int len) {
    string s = rnd(0, 1) ? "-" : "";
    s += char('0' + rnd(1, 9));
    while (--len) s += char('0' + rnd(0, 9));
    return s;
}

int main() {
    for (int it = 0; it < 20000; it++) {
        long long ra = pow(10.0, rnd(1, 18)), rb = pow(10.0, rnd(1, 18));
        long long a = rnd(-ra, ra), b = rnd(-rb, rb);
        bigint A(a), B(b);
        CHECK(str(A) == str((__int128)a));
        CHECK(str(A + B) == str((__int128)a + b));
        CHECK(str(A - B) == str((__int128)a - b));
        CHECK(str(A * B) == str((__int128)a * b));
        CHECK((A < B) == (a < b) && (A == B) == (a == b));
        if (b) CHECK(str(A / B) == str((__int128)a / b) && str(A % B) == str((__int128)a % b));
    }
    for (int it = 0; it < 300; it++) {
        string s = digits(rnd(1, 700));
        bigint a(s), b(digits(rnd(1, 700))), c(digits(rnd(1, 700)));
        CHECK(str(a) == s);
        CHECK((a + b) * c == a * c + b * c);
        bigint q = a / b, r = a % b;
        CHECK(q * b + r == a && r.abs() < b.abs());
    }
    CHECK(str(bigint(2) ^ bigint(100)) == "1267650600228229401496703205376");
    CHECK(gcd(bigint(84), bigint(36)) == bigint(12) && lcm(bigint(4), bigint(6)) == bigint(12));
}
