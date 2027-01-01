#include <bits/stdc++.h>
using namespace std;
int d[20], g[20][100010], f[1 << 20];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> d[i];
    string a;
    cin >> a;
    for (int i = 0; i < n; ++i)
    {
        g[i][m] = m + 1;
        int len = 0;
        for (int t = m - 1; t >= 0; --t)
        {
            if (a[t] == '1')
                ++len;
            else
                len = 0;
            g[i][t] = (len >= d[i] ? t + d[i] : g[i][t + 1]);
        }
    }
    int all = (1 << n) - 1;
    fill(f + 1, f + all + 1, m + 1);
    for (int s = 0; s < all; ++s)
        if (f[s] <= m)
        {
            for (int i = 0; i < n; ++i)
                if (!(s >> i & 1))
                {
                    int t = s | (1 << i);
                    f[t] = min(f[t], g[i][f[s]]);
                }
        }
    cout << (f[all] <= m ? f[all] : -1);
}
