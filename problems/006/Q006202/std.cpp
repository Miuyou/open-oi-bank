#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
long long get(long long a, long long p)
{
    if (!a)
        return 0;
    if (power(a, (p - 1) / 2, p) != 1)
        return -1;
    int k = 0;
    long long q = p - 1;
    while (q % 2 == 0)
    {
        q /= 2;
        ++k;
    }
    if (k == 1)
        return power(a, (p + 1) / 4, p);
    mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> pick(1, p - 1);
    long long z;
    do
    {
        z = pick(gen);
    } while (power(z, (p - 1) / 2, p) == 1);
    long long b = power(z, q, p), x = power(a, (q + 1) / 2, p), t = power(a, q, p);
    while (t != 1)
    {
        int i = 0;
        long long u = t;
        while (u != 1)
        {
            ++i;
            u = u * u % p;
        }
        long long y = power(b, 1LL << (k - i - 1), p);
        x = x * y % p;
        b = y * y % p;
        t = t * b % p;
        k = i;
    }
    return x;
}
int main()
{
    long long p, a, l, r;
    cin >> p >> a >> l >> r;
    long long x = get(a, p), ans = 0, t = r + 1;
    if (x >= 0)
        for (long long y : {x, p - x})
        {
            if (y == p)
                continue;
            if (y < l)
                y += (l - y + p - 1) / p * p;
            if (y <= r)
            {
                ans += (r - y) / p + 1;
                t = min(t, y);
            }
        }
    cout << ans << " " << (ans ? t : -1);
}
