#include <bits/stdc++.h>
using namespace std;
const int M = 1 << 11;
int w[12], occ[M];
long long f[M], g[M];
vector<int> a, pre[M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int s = 0; s < (1 << (m - 1)); ++s)
    {
        if (s & (s << 1))
            continue;
        a.push_back(s);
        occ[s] = s | (s << 1);
        f[s] = -1;
    }
    for (int t : a)
    {
        for (int s : a)
            if (!(occ[t] & occ[s]))
                pre[t].push_back(s);
    }
    f[0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j < m - 1; ++j)
            cin >> w[j];
        for (int t : a)
        {
            long long v = 0;
            for (int j = 0; j < m - 1; ++j)
                if (t >> j & 1)
                    v += w[j];
            long long best = 0;
            for (int s : pre[t])
                best = max(best, f[s]);
            g[t] = best + v;
        }
        for (int s : a)
            f[s] = g[s];
    }
    long long ans = 0;
    for (int s : a)
        ans = max(ans, f[s]);
    cout << ans;
}
