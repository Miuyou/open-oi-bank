#include <bits/stdc++.h>
using namespace std;
const int M = 200000, mod = 1000000007;
int p[M + 1], f[M + 1], g[M + 1];
int main()
{
    for (int i = 2; i <= M; ++i)
    {
        if (p[i])
            continue;
        p[i] = i;
        if (i > M / i)
            continue;
        for (int j = i * i; j <= M; j += i)
        {
            if (!p[j])
                p[j] = i;
        }
    }
    for (int x = 2; x <= M; ++x)
    {
        if (p[x] == x)
        {
            g[x] = 1;
            continue;
        }
        f[x] = M;
        int y = x;
        while (y > 1)
        {
            int d = p[y], k = x - d;
            if (f[k] + 1 < f[x])
                f[x] = f[k] + 1, g[x] = g[k];
            else if (f[k] + 1 == f[x])
                g[x] = (g[x] + g[k]) % mod;
            while (y % d == 0)
                y /= d;
        }
    }
    int q;
    cin >> q;
    while (q--)
    {
        int x;
        cin >> x;
        cout << f[x] << " " << g[x] << "\n";
    }
}
