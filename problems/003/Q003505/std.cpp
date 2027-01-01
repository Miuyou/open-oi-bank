#include <bits/stdc++.h>
using namespace std;
const int N = 300005;
const long long inf = 1LL << 60;
long long x[N], f[N];
int a[N], b[N];
int main()
{
    int n, d, t, l = 0, r = 0, u = 0, v = 0, p = 0;
    cin >> n >> d >> t;
    for (int i = 1; i <= n; ++i)
    {
        int c;
        scanf("%lld%d", &x[i], &c);
        while (p < i && x[p] <= x[i] - t)
        {
            if (f[p] != inf)
            {
                while (l < r && f[a[r - 1]] - x[a[r - 1]] >= f[p] - x[p])
                    --r;
                a[r++] = p;
            }
            ++p;
        }
        while (l < r && x[a[l]] < x[i] - d)
            ++l;
        int j = i - 1;
        if (f[j] != inf)
        {
            while (u < v && f[b[v - 1]] + x[b[v - 1]] >= f[j] + x[j])
                --v;
            b[v++] = j;
        }
        while (u < v && x[b[u]] <= x[i] - t)
            ++u;
        f[i] = inf;
        if (l < r)
            f[i] = c + x[i] - t + f[a[l]] - x[a[l]];
        if (u < v)
            f[i] = min(f[i], c + 1LL * t - x[i] + f[b[u]] + x[b[u]]);
    }
    if (f[n] == inf)
        cout << -1;
    else
        cout << f[n];
}
