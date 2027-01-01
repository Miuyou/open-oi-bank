#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[1005], g[1005];
int q[1005];
int main()
{
    int n, m, s;
    cin >> n >> m >> s;
    fill(f + 1, f + m + 1, inf);
    f[s] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, l = 0, r = 0, p = 1;
        cin >> a >> b;
        for (int j = 1; j <= m; ++j)
        {
            int c;
            scanf("%d", &c);
            while (p <= m && p <= j + a)
            {
                if (f[p] != inf)
                {
                    while (l < r && f[q[r - 1]] >= f[p])
                        --r;
                    q[r++] = p;
                }
                ++p;
            }
            while (l < r && q[l] < j - b)
                ++l;
            g[j] = inf;
            if (l < r && c != -1)
                g[j] = f[q[l]] + c;
        }
        for (int j = 1; j <= m; ++j)
            f[j] = g[j];
    }
    long long ans = *min_element(f + 1, f + m + 1);
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
