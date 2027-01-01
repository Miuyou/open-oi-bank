#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 60;
long long f[N], g[N], a[N];
int q[N];
int main()
{
    int n, t;
    cin >> n >> t;
    fill(f + 1, f + t + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        int w, u, v, c, s;
        cin >> w >> u >> v >> c >> s;
        for (int r = 0; r < w && r <= t; ++r)
        {
            int l = 0, h = 0;
            for (int j = 0, x = r; x <= t; ++j, x += w)
            {
                int k = j - u;
                if (k >= 0 && f[r + k * w] != inf)
                {
                    a[k] = f[r + k * w] - 1LL * k * c;
                    while (l < h && a[q[h - 1]] >= a[k])
                        --h;
                    q[h++] = k;
                }
                while (l < h && q[l] < j - v)
                    ++l;
                g[x] = f[x];
                if (l < h)
                    g[x] = min(g[x], a[q[l]] + s + 1LL * j * c);
            }
        }
        for (int x = 0; x <= t; ++x)
            f[x] = g[x];
    }
    if (f[t] == inf)
        cout << -1;
    else
        cout << f[t];
}
