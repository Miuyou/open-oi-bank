#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[3010], g[3010];
int main()
{
    int n, m, b;
    cin >> n >> m >> b;
    fill(f, f + m + 1, -inf);
    f[b] = 0;
    while (n--)
    {
        long long p;
        cin >> p;
        fill(g, g + m + 1, -inf);
        for (int j = 1; j <= 3; ++j)
        {
            int a, w;
            cin >> a >> w;
            for (int x = 0; x <= m; ++x)
            {
                int y = x + a;
                if (f[x] == -inf || y < 0)
                    continue;
                int t = min(y, m);
                g[t] = max(g[t], f[x] + w - p * max(0, y - m));
            }
        }
        copy(g, g + m + 1, f);
    }
    long long ans = *max_element(f, f + m + 1);
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
