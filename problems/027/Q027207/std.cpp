#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
const int P = 998244353;
int f[21][N], g[21][N], a[N], b[N], h[N], m;

void sum(int v[])
{
    for (int d = 1; d < m; d *= 2)
    {
        for (int l = 0; l < m; l += d * 2)
        {
            for (int j = l; j < l + d; ++j)
            {
                v[j + d] += v[j];
                if (v[j + d] >= P)
                    v[j + d] -= P;
            }
        }
    }
}

int main()
{
    int n;
    cin >> n;
    m = 1 << n;
    for (int s = 0; s < m; ++s)
        cin >> f[__builtin_popcount(s)][s];
    for (int s = 0; s < m; ++s)
        cin >> g[__builtin_popcount(s)][s];
    for (int i = 0; i <= n; ++i)
    {
        sum(f[i]);
        sum(g[i]);
    }
    for (int k = 0; k <= n + 1; ++k)
    {
        fill(h, h + m, 0);
        for (int i = max(0, k - n); i <= min(k, n); ++i)
        {
            for (int s = 0; s < m; ++s)
                h[s] = (h[s] + 1LL * f[i][s] * g[k - i][s]) % P;
        }
        for (int d = m / 2; d; d /= 2)
        {
            for (int l = 0; l < m; l += d * 2)
            {
                for (int j = l; j < l + d; ++j)
                {
                    h[j + d] -= h[j];
                    if (h[j + d] < 0)
                        h[j + d] += P;
                }
            }
        }
        for (int s = 0; s < m; ++s)
        {
            int t = __builtin_popcount(s);
            if (t == k)
                a[s] = h[s];
            if (t + 1 == k)
                b[s] = h[s];
        }
    }
    for (int i = 0; i < m; ++i)
        printf("%d%c", a[i], i == m - 1 ? '\n' : ' ');
    for (int i = 0; i < m; ++i)
        printf("%d%c", b[i], i == m - 1 ? '\n' : ' ');
}
