#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
long long b;
long long get(long long n)
{
    long long ans = 0;
    for (long long p = 1; p <= n;)
    {
        long long r = p > n / b ? n : p * b - 1;
        long long k = (r - p + 1) % mod;
        ans = (ans + k * (k + 1) / 2) % mod;
        if (r == n)
            break;
        p *= b;
    }
    return ans;
}
int main()
{
    long long l, r;
    cin >> l >> r >> b;
    cout << (get(r) - get(l - 1) + mod) % mod;
}
