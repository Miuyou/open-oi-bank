#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
int st[1000010];
int main()
{
    int n, k, p = 0, top = 0;
    cin >> n >> k;
    while (k--)
    {
        int x;
        scanf("%d", &x);
        while (p < x)
            st[++top] = ++p;
        if (!top || st[top] != x)
        {
            cout << "0\n";
            return 0;
        }
        --top;
    }
    int a = n - p, d = 2 * a + top;
    init(d);
    cout << (C(d, a) - C(d, a + top + 1) + mod) % mod << "\n";
}
