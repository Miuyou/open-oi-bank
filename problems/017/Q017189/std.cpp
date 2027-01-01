#include <bits/stdc++.h>
using namespace std;
const int N = 3010;
const long long inf = 1LL << 60;
long long c[N], w[N], f[N];
int b[N];
int main()
{
    int n, m, d, last = 0;
    cin >> n >> m >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> c[i];
        b[i] = n + 1;
    }
    while (m--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        w[x] += z;
        b[x] = min(b[x], y);
        last = max(last, x);
    }
    for (int i = 1; i <= n; ++i)
    {
        f[i] = inf;
        long long s = 0;
        for (int t = i; t >= 1; --t)
        {
            if (b[t] < i)
                break;
            s += (i - t) * w[t];
            int p = t - 1;
            if (!p || i - p >= d)
                f[i] = min(f[i], f[p] + s + c[i]);
        }
    }
    long long ans = *min_element(f + last, f + n + 1);
    cout << (ans == inf ? -1 : ans);
}
