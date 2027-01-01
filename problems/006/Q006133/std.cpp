#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long s(long long n)
{
    n %= mod;
    return n * (n + 1) / 2 % mod;
}
int main()
{
    long long n;
    cin >> n;
    long long ans = 0;
    for (long long i = 1, j; i <= n; i = j + 1)
    {
        j = n / (n / i);
        ans = (ans + (s(j) - s(i - 1)) * s(n / i)) % mod;
    }
    for (long long i = 1; i * i <= n; ++i)
        ans = (ans - i * i) % mod;
    cout << (ans + mod) % mod * ((mod + 1) / 2) % mod;
}
