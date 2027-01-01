#include <bits/stdc++.h>
using namespace std;
const int N = 1010, M = 10010;
vector<int> v[N];
int w[N], c[N], a[N];
long long f[M], g[M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int t;
        cin >> t >> w[i] >> c[i] >> a[i];
        v[t].push_back(i);
    }
    for (int t = 1; t <= n; ++t)
    {
        if (v[t].empty())
            continue;
        fill(g, g + m + 1, -1);
        for (int i : v[t])
        {
            for (int j = m; j >= w[i]; --j)
            {
                int x = j - w[i];
                if (x >= c[i])
                    g[j] = max(g[j], f[x - c[i]] + a[i]);
                if (g[x] >= 0)
                    g[j] = max(g[j], g[x] + a[i]);
            }
        }
        for (int j = 0; j <= m; ++j)
            f[j] = max(f[j], g[j]);
    }
    cout << f[m];
}
