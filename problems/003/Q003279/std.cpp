#include <bits/stdc++.h>
using namespace std;
const int N = 50010;
const long long inf = 1LL << 60;
long long f[N][2], g[N][2];
int main()
{
    int n, a;
    long long b, s = 0;
    cin >> n >> a >> b;
    for (int j = 1; j <= a; ++j)
        f[j][0] = f[j][1] = inf;
    for (int i = 1; i <= n; ++i)
    {
        long long w, c;
        cin >> w >> c;
        s += w;
        for (int j = 0; j <= a; ++j)
        {
            g[j][0] = g[j][1] = inf;
            if (s - j < 0 || s - j > b)
                continue;
            if (j >= w)
                g[j][0] = min(f[j - w][0], f[j - w][1] + c);
            g[j][1] = min(f[j][1], f[j][0] + c);
        }
        for (int j = 0; j <= a; ++j)
        {
            f[j][0] = g[j][0];
            f[j][1] = g[j][1];
        }
    }
    long long ans = inf;
    for (int j = 0; j <= a; ++j)
        ans = min({ans, f[j][0], f[j][1]});
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
