#include <bits/stdc++.h>
using namespace std;
const int N = 65;
const long long inf = 1LL << 60;
int s[1 << 10], a[10];
long long w[N], f[2][N][N];
int main()
{
    int n, m, t = 0;
    cin >> n >> m;
    for (int x = 0; x < (1 << m); ++x)
    {
        if ((x & (x << 1)) || (x & (x << 2)))
            continue;
        s[t++] = x;
    }
    for (int j = 0; j < t; ++j)
        fill(f[0][j], f[0][j] + t, -inf);
    f[0][0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int p = i & 1, q = p ^ 1;
        for (int j = 0; j < m; ++j)
            cin >> a[j];
        for (int j = 0; j < t; ++j)
        {
            fill(f[p][j], f[p][j] + t, -inf);
            w[j] = 0;
            for (int k = 0; k < m; ++k)
                if (s[j] >> k & 1)
                    w[j] += a[k];
        }
        for (int j = 0; j < t; ++j)
        {
            for (int k = 0; k < t; ++k)
            {
                if (f[q][j][k] == -inf)
                    continue;
                int mask = s[j] | s[k];
                for (int l = 0; l < t; ++l)
                {
                    if (mask & s[l])
                        continue;
                    f[p][k][l] = max(f[p][k][l], f[q][j][k] + w[l]);
                }
            }
        }
    }
    long long ans = 0;
    for (int j = 0; j < t; ++j)
        for (int k = 0; k < t; ++k)
            ans = max(ans, f[n & 1][j][k]);
    cout << ans;
}
