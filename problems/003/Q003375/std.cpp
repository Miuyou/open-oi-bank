#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 14;
long long f[N], g[N], sum[N], w[15];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> w[i];
    int all = (1 << n) - 1;
    for (int s = 1; s <= all; ++s)
    {
        for (int i = 0; i < n; ++i)
            if (s >> i & 1)
                sum[s] += w[i];
    }
    fill(f + 1, f + all + 1, 1LL << 60);
    while (m--)
    {
        long long h, c;
        cin >> h >> c;
        for (int s = 0; s <= all; ++s)
        {
            g[s] = f[s];
            for (int t = s; t; t = (t - 1) & s)
            {
                long long d = max(0LL, sum[t] - h);
                g[s] = min(g[s], f[s ^ t] + c + d * d);
            }
        }
        copy(g, g + all + 1, f);
    }
    cout << f[all];
}
