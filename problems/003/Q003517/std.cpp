#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[2005], g[2005], a[2005];
int q[2005];
int main()
{
    int n, c;
    cin >> n >> c;
    fill(f + 1, f + c + 1, inf);
    while (n--)
    {
        int d, b, p, h;
        cin >> d >> b >> p >> h;
        int l = 0, r = 0, x = 0;
        for (int j = 0; j <= c; ++j)
        {
            while (x <= c && x <= j + d)
            {
                if (f[x] != inf)
                {
                    a[x] = f[x] - 1LL * p * x;
                    while (l < r && a[q[r - 1]] >= a[x])
                        --r;
                    q[r++] = x;
                }
                ++x;
            }
            while (l < r && q[l] < j + d - b)
                ++l;
            g[j] = inf;
            if (l < r)
                g[j] = a[q[l]] + 1LL * p * (j + d) + 1LL * h * j;
        }
        for (int j = 0; j <= c; ++j)
            f[j] = g[j];
    }
    if (f[0] == inf)
        cout << -1;
    else
        cout << f[0];
}
