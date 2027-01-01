#include <bits/stdc++.h>
using namespace std;
long long exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1;
        y = 0;
        return a;
    }
    long long d = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return d;
}
long long join(long long x, long long p, long long m, long long a)
{
    long long u, v;
    exgcd(p % m, m, u, v);
    long long d = ((a - x % m) * u % m + m) % m;
    return x + d * p;
}
int n;
long long m[20], a[20], k;
long long dfs(int i, long long x, long long p)
{
    if (i > n)
    {
        if (x == 0)
            return k / p;
        return x > k ? 0 : (k - x) / p + 1;
    }
    return dfs(i + 1, x, p) - dfs(i + 1, join(x, p, m[i], a[i]), p * m[i]);
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> m[i] >> a[i];
    cout << dfs(1, 0, 1);
}
