#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
int a[N], p[N], w[N];
long long s[N], f[N], g[N], v[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i < n; ++i)
    {
        int c;
        cin >> a[i] >> c >> p[i] >> w[i];
        s[i] = s[i - 1] + c;
    }
    fill(f + 1, f + n + 1, inf);
    while (k--)
    {
        g[0] = inf;
        long long best = v[0] = f[0];
        for (int j = 1; j <= n; ++j)
        {
            g[j] = best == inf ? inf : best + s[j - 1] + a[j];
            if (j == n)
                break;
            int x = p[j];
            if (v[x] != inf)
            {
                v[x] -= w[j];
                best = min(best, v[x]);
            }
            v[j] = f[j] == inf ? inf : f[j] - s[j];
            best = min(best, v[j]);
        }
        copy(g, g + n + 1, f);
    }
    cout << f[n];
}
