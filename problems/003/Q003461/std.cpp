#include <bits/stdc++.h>
using namespace std;
double f[2505], g[2505];
int main()
{
    int n, h, s, t;
    cin >> n >> h >> s >> t;
    f[s] = 1;
    while (n--)
    {
        int p, a, b;
        cin >> p >> a >> b;
        double r = p / 100.0;
        fill(g, g + h + 1, 0.0);
        for (int x = 0; x <= h; ++x)
        {
            g[min(h, x + a)] += r * f[x];
            if (x >= b)
                g[x - b] += (1 - r) * f[x];
        }
        copy(g, g + h + 1, f);
    }
    printf("%.12f\n", accumulate(f + t, f + h + 1, 0.0));
}
