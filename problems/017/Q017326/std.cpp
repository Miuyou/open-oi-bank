#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int c[1010], p[1010];
long long f[1010], g[1010];
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    p[0] = 1 % m;
    for (int i = 1; i < n; ++i)
        p[i] = 10 * p[i - 1] % m;
    fill(f + 1, f + m, inf);
    for (int i = 1; i <= n / 2; ++i)
    {
        int j = n + 1 - i;
        fill(g, g + m, inf);
        for (int d = 0; d <= 9; ++d)
        {
            int v = d * p[n - i] + (9 - d) * p[n - j];
            int w = (s[i - 1] - '0' != d) * c[i] + (s[j - 1] - '0' != 9 - d) * c[j];
            for (int r = 0; r < m; ++r)
                if (f[r] != inf)
                {
                    int t = (r + v) % m;
                    g[t] = min(g[t], f[r] + w);
                }
        }
        copy(g, g + m, f);
    }
    cout << (f[0] == inf ? -1 : f[0]);
}
