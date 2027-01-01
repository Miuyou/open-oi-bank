#include <bits/stdc++.h>
using namespace std;
struct Factor
{
    long long p;
    int e;
};
int split(long long n, Factor f[])
{
    int t = 0;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        int e = 0;
        while (n % p == 0)
        {
            n /= p;
            ++e;
        }
        f[++t] = {p, e};
    }
    if (n > 1)
        f[++t] = {n, 1};
    return t;
}
Factor a[45], b[45];
int main()
{
    long long u, v;
    cin >> u >> v;
    if (u == 1 || v == 1)
    {
        puts(u == v ? "1 1" : "-1");
        return 0;
    }
    int n = split(u, a), m = split(v, b);
    if (n != m)
    {
        puts("-1");
        return 0;
    }
    int g = gcd(a[1].e, b[1].e);
    int x = b[1].e / g, y = a[1].e / g;
    for (int i = 1; i <= n; ++i)
    {
        if (a[i].p != b[i].p || a[i].e * x != b[i].e * y)
        {
            puts("-1");
            return 0;
        }
    }
    cout << x << ' ' << y;
}
