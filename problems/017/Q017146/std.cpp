#include <bits/stdc++.h>
using namespace std;
const int N = 50010, inf = 1000000000;
int f[N], g[N], q[N];
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    fill(f + 1, f + m + 1, inf);
    while (n--)
    {
        int d, k, h;
        cin >> d >> k >> h;
        for (int r = 0; r < d; ++r)
        {
            int L = (m - r) / d, l = 1, u = 0, j = 0;
            for (int t = 0; t <= L; ++t)
            {
                while (j <= min(L, t + k))
                {
                    while (l <= u && f[r + q[u] * d] >= f[r + j * d])
                        --u;
                    q[++u] = j++;
                }
                while (q[l] < t - k)
                    ++l;
                int x = r + t * d, v = f[r + q[l] * d];
                g[x] = v == inf ? inf : v + abs(x - h);
            }
        }
        copy(g, g + m + 1, f);
    }
    cout << (f[b] == inf ? -1 : f[b]);
}
