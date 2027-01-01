#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int mod = 1000000007;
long long power(long long a, int k)
{
    long long ans = 1;
    while (k)
    {
        if (k & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        k >>= 1;
    }
    return ans;
}
int c[N];
long long fac[N];
int main()
{
    int n, q;
    cin >> n >> q;
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    long long prod = 1;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &c[i]);
        --c[i];
        prod = prod * fac[c[i]] % mod;
    }
    long long base = 1;
    if (n >= 3)
        base = fac[n - 3] * power(prod, mod - 2) % mod;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (n == 2)
            puts("1");
        else
            printf("%lld\n", base * (c[x] + c[y]) % mod);
    }
}
