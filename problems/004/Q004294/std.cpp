#include <bits/stdc++.h>
using namespace std;
struct Line
{
    long long a, b, c;
} l[310];
int main()
{
    int n;
    long long h, u, v;
    cin >> n >> h >> u >> v;
    for (int i = 1; i <= n; ++i)
        cin >> l[i].a >> l[i].b >> l[i].c;
    l[++n] = {-1, 0, 0};
    l[++n] = {0, -1, 0};
    l[++n] = {1, 0, h};
    l[++n] = {0, 1, h};
    long long p = 0, q = 0;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j < i; ++j)
        {
            auto [a, b, c] = l[i];
            auto [d, e, f] = l[j];
            long long z = a * e - b * d, x = c * e - b * f, y = a * f - c * d;
            if (!z)
                continue;
            if (z < 0)
                z = -z, x = -x, y = -y;
            bool ok = true;
            for (int k = 1; k <= n; ++k)
                if (l[k].a * x + l[k].b * y > l[k].c * z)
                {
                    ok = false;
                    break;
                }
            if (!ok)
                continue;
            long long t = u * x + v * y;
            if (!q || (__int128)t * q > (__int128)p * z)
                p = t, q = z;
        }
    if (!q)
        cout << "EMPTY";
    else
        cout << p / gcd(p, q) << " " << q / gcd(p, q);
}
