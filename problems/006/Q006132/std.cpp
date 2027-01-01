#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long s(long long n)
{
    n %= mod;
    return n * (n + 1) / 2 % mod;
}
long long get(long long n)
{
    long long ans = -s(n);
    for (long long i = 1, j; i <= n; i = j + 1)
    {
        j = n / (n / i);
        ans = (ans + n / i % mod * (s(j) - s(i - 1))) % mod;
    }
    return ans;
}
int main()
{
    long long l, r;
    cin >> l >> r;
    cout << ((get(r) - get(l - 1)) % mod + mod) % mod;
}
