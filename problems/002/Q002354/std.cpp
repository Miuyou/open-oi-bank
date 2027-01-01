#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
const long long inf = 1000000000000000000LL;
long long f[N], g[N], s[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int j = 1; j <= k; ++j)
        f[j] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        int m;
        cin >> m;
        for (int j = 1; j <= m; ++j)
        {
            int x;
            cin >> x;
            s[j] = s[j - 1] + x;
        }
        fill(g, g + k + 1, -inf);
        for (int j = 0; j <= k; ++j)
        {
            for (int t = 0; t <= min(j, m); ++t)
            {
                if (f[j - t] != -inf)
                    g[j] = max(g[j], f[j - t] + s[t]);
            }
        }
        copy(g, g + k + 1, f);
    }
    cout << f[k];
}
