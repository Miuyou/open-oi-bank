#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long v, h, a[20], b[20], d[20], f[1 << 20];
int main()
{
    int n, need = 0;
    cin >> n >> v >> h;
    for (int i = 0; i < n; ++i)
    {
        int t;
        cin >> a[i] >> b[i] >> d[i] >> t;
        if (t)
            need |= 1 << i;
    }
    fill(f + 1, f + (1 << n), inf);
    long long ans = inf;
    for (int x = 0; x < (1 << n); ++x)
        if (f[x] != inf)
        {
            long long s = v;
            for (int i = 0; i < n; ++i)
                if (x >> i & 1)
                    s += b[i];
            if ((x & need) == need)
                ans = min(ans, f[x] + (h + s - 1) / s);
            for (int i = 0; i < n; ++i)
                if (!(x >> i & 1))
                {
                    long long t = f[x] + (a[i] + s - 1) / s;
                    int y = x | (1 << i);
                    if (t <= d[i])
                        f[y] = min(f[y], t);
                }
        }
    cout << (ans == inf ? -1 : ans);
}
