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
bool person[1000010], coat[1000010];
int main()
{
    int n, m, c = 0;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        if (x == y)
        {
            cout << 0;
            return 0;
        }
        person[x] = coat[y] = true;
    }
    for (int i = 1; i <= n; ++i)
        c += !person[i] && !coat[i];
    int r = n - m;
    init(r);
    long long ans = 0;
    for (int i = 0; i <= c; ++i)
    {
        long long t = C(c, i) * fac[r - i] % mod;
        if (i & 1)
            ans -= t;
        else
            ans += t;
    }
    cout << (ans % mod + mod) % mod;
}
