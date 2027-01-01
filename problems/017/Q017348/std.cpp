#include <bits/stdc++.h>
using namespace std;
long long f[3010], g[3010];
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    fill(f, f + m + 1, -1);
    f[b] = 0;
    while (n--)
    {
        int k, w;
        cin >> k >> w;
        long long l = 0, r = 0, s = 0;
        while (k--)
        {
            int v;
            cin >> v;
            s += v;
            l = min(l, s);
            r = max(r, s);
        }
        copy(f, f + m + 1, g);
        for (int x = 0; x <= m; ++x)
        {
            if (f[x] < 0 || x + l < 0 || x + r > m)
                continue;
            g[x + s] = max(g[x + s], f[x] + w);
        }
        copy(g, g + m + 1, f);
    }
    cout << *max_element(f, f + m + 1);
}
