#include <bits/stdc++.h>
using namespace std;
int a[200010], b[200010];
int main()
{
    int n;
    long long k, m, x;
    cin >> n >> k >> m >> x;
    long long u = 1, v = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        u = u * a[i] % m;
        v = (v * a[i] + b[i]) % m;
    }
    for (long long t = k / n; t; t >>= 1)
    {
        if (t & 1)
            x = (u * x + v) % m;
        v = (u * v + v) % m;
        u = u * u % m;
    }
    for (int i = 1; i <= k % n; ++i)
        x = (a[i] * x + b[i]) % m;
    cout << x;
}
