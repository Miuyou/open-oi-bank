#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 6;
const long long inf = 1LL << 60;
int mask[65], need[65], c[7];
long long f[2][N][N], w[N];
void cost(int m)
{
    for (int s = 0; s < (1 << m); ++s)
    {
        w[s] = 0;
        for (int j = 0; j < m; ++j)
            if (s >> j & 1)
                w[s] += c[j];
    }
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        char a[10];
        cin >> a;
        for (int j = 0; j < m; ++j)
        {
            if (a[j] != '?')
                mask[i] |= 1 << j;
            if (a[j] == '1')
                need[i] |= 1 << j;
        }
    }
    int lim = 1 << m;
    for (int j = 0; j < m; ++j)
        cin >> c[j];
    cost(m);
    for (int a = 0; a < lim; ++a)
        fill(f[0][a], f[0][a] + lim, inf);
    for (int b = 0; b < lim; ++b)
        f[0][0][b] = w[b];
    for (int i = 1; i <= n; ++i)
    {
        int p = i & 1, q = p ^ 1;
        for (int a = 0; a < lim; ++a)
            fill(f[p][a], f[p][a] + lim, inf);
        if (i < n)
        {
            for (int j = 0; j < m; ++j)
                cin >> c[j];
            cost(m);
        }
        for (int a = 0; a < lim; ++a)
        {
            for (int b = 0; b < lim; ++b)
            {
                if (f[q][a][b] == inf)
                    continue;
                int base = a ^ b ^ (b << 1) ^ (b >> 1);
                for (int t = 0; t < (i < n ? lim : 1); ++t)
                {
                    if (((base ^ t) & mask[i]) != need[i])
                        continue;
                    f[p][b][t] = min(f[p][b][t], f[q][a][b] + w[t]);
                }
            }
        }
    }
    long long ans = inf;
    for (int b = 0; b < lim; ++b)
        ans = min(ans, f[n & 1][b][0]);
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
