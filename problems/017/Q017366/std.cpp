#include <bits/stdc++.h>
using namespace std;
const long long mod = 1000000007;
long long power(long long a, long long b)
{
    long long r = 1;
    while (b)
    {
        if (b & 1)
            r = r * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return r;
}
int main()
{
    int n;
    cin >> n;
    long long inv = power(100, mod - 2);
    long long a = 0, b = 0, c = 0, d = 0, e = 0;
    while (n--)
    {
        int x;
        cin >> x;
        long long p = x * inv % mod;
        long long na = p * (a + 1) % mod, nb = p * (b + 2 * a + 1) % mod;
        long long v = p * (e + c) % mod;
        a = na;
        b = nb;
        c = (c + a) % mod;
        d = (d + 2 * v + b) % mod;
        e = (v + b) % mod;
    }
    cout << (d - c * c % mod + mod) % mod;
}
