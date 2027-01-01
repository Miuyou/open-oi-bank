#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[50010], g[50010];
int main()
{
    int n, s = 0;
    cin >> n;
    while (n--)
    {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        int t = s + max(a, c);
        fill(g, g + t + 1, inf);
        for (int j = 0; j <= s; ++j)
        {
            if (f[j] == inf)
                continue;
            g[j + a] = min(g[j + a], f[j] + b);
            g[j + c] = min(g[j + c], f[j] + d);
        }
        copy(g, g + t + 1, f);
        s = t;
    }
    long long ans = inf;
    for (int j = 0; j <= s; ++j)
        ans = min(ans, max(1LL * j, f[j]));
    cout << ans;
}
