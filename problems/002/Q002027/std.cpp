#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int a[2010], b[2010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++a[(x % m + m) % m];
    }
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++b[(x % m + m) % m];
    }
    long long ways = 1;
    for (int r = 0; r < m; ++r)
        for (int j = 1; j <= a[r]; ++j)
            ways = ways * j % mod;
    int cnt = 0, pos = -1;
    for (int t = 0; t < m; ++t)
    {
        bool ok = true;
        for (int r = 0; r < m; ++r)
        {
            if (a[r] != b[(t - r + m) % m])
            {
                ok = false;
                break;
            }
        }
        if (ok)
        {
            ++cnt;
            if (pos == -1)
                pos = t;
        }
    }
    cout << cnt << ' ' << pos << ' ' << ways * cnt % mod;
}
