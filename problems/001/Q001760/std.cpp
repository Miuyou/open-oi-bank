#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 100 + 5;
const int M = 200000 + 10;
struct node
{
    int x[2], y[2], z[2], v;
} a[M];
ll d[N][N][N], b;
int n, m, h;
int check(int t)
{
    for (int i = 1; i <= n + 1; ++i)
    {
        for (int j = 1; j <= m + 1; ++j)
            fill(d[i][j] + 1, d[i][j] + h + 2, 0);
    }
    for (int o = 1; o <= t; ++o)
    {
        node &u = a[o];
        for (int i = 0; i < 2; ++i)
        {
            for (int j = 0; j < 2; ++j)
            {
                for (int k = 0; k < 2; ++k)
                {
                    d[u.x[i]][u.y[j]][u.z[k]] += (i ^ j ^ k) ? -u.v : u.v;
                }
            }
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            for (int k = 1; k <= h; ++k)
                d[i][j][k] += d[i - 1][j][k];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            for (int k = 1; k <= h; ++k)
                d[i][j][k] += d[i][j - 1][k];
        }
    }
    int ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            for (int k = 1; k <= h; ++k)
            {
                d[i][j][k] += d[i][j][k - 1];
                if (d[i][j][k] > b)
                    ans++;
            }
        }
    }
    return ans;
}
int main()
{
    int q;
    cin >> n >> m >> h >> q >> b;
    for (int i = 1; i <= q; ++i)
    {
        node &u = a[i];
        scanf("%d%d%d%d%d%d%d", &u.x[0], &u.x[1], &u.y[0], &u.y[1], &u.z[0], &u.z[1], &u.v);
        u.x[1]++;
        u.y[1]++;
        u.z[1]++;
    }
    int l = 0, r = q, ans = check(q);
    if (!ans)
    {
        cout << "0 0";
        return 0;
    }
    while (l + 1 < r)
    {
        int mid = (l + r) / 2, z = check(mid);
        if (z)
            r = mid, ans = z;
        else
            l = mid;
    }
    cout << r << " " << ans;
}
