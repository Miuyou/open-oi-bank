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
int main()
{
    int n;
    cin >> n;
    long long x = 0, p = 1;
    while (n--)
    {
        int m, b;
        cin >> m >> b;
        --b;
        for (int i = 1; i < m; ++i)
        {
            int y;
            cin >> y;
            if (y != (i + b) % m + 1)
            {
                cout << -1;
                return 0;
            }
        }
        long long u, v, d = exgcd(p % m, m, u, v), k = m / d, t = b - x % m;
        if (t % d)
        {
            cout << -1;
            return 0;
        }
        x += ((t / d * u % k + k) % k) * p;
        p *= k;
    }
    cout << x;
}
