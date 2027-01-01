#include <bits/stdc++.h>
using namespace std;
const long long neg = -(1LL << 60);
int w[310];
long long p[610], f[310], g[310];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < m; ++i)
        cin >> w[i];
    for (int i = 1; i <= 2 * m; ++i)
        p[i] = p[i - 1] + w[(i - 1) % m];
    fill(f + 1, f + m, neg);
    while (n--)
    {
        int l, a;
        cin >> l >> a;
        int q = l / m, r = l % m;
        copy(f, f + m, g);
        for (int j = 0; j < m; ++j)
            if (f[j] != neg)
            {
                long long v = a * (q * p[m] + p[j + r] - p[j]);
                int t = (j + r) % m;
                g[t] = max(g[t], f[j] + v);
            }
        copy(g, g + m, f);
    }
    cout << *max_element(f, f + m);
}
