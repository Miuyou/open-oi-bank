#include <bits/stdc++.h>
using namespace std;
long long m;
struct node
{
    long long a[3][3];
};
node mul(node x, node y)
{
    node z = {};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            for (int k = 0; k < 3; ++k)
                z.a[i][j] = (z.a[i][j] + x.a[i][k] * y.a[k][j]) % m;
    return z;
}
int main()
{
    long long n, a, d;
    cin >> n >> a >> d >> m;
    long long z = 0, p = 10;
    while (n)
    {
        while (p <= a)
            p *= 10;
        long long k = d ? min(n, (p - 1 - a) / d + 1) : n;
        node f = {{{p % m, 1, 0}, {0, 1, d % m}, {0, 0, 1}}}, g = {{{1, 0, 0}, {0, 1, 0}, {0, 0, 1}}};
        for (long long t = k; t; t >>= 1)
        {
            if (t & 1)
                g = mul(g, f);
            f = mul(f, f);
        }
        z = (g.a[0][0] * z + g.a[0][1] * (a % m) + g.a[0][2]) % m;
        a += k * d;
        n -= k;
    }
    cout << z;
}
