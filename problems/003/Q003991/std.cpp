#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
int n, m, a[N][N];
long long bit[N][N];
void add(int x, int y, long long d)
{
    for (int i = x; i <= n; i += i & -i)
    {
        for (int j = y; j <= m; j += j & -j)
            bit[i][j] += d;
    }
}
long long query(int x, int y)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
    {
        for (int j = y; j; j -= j & -j)
            s += bit[i][j];
    }
    return s;
}
int main()
{
    int q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            scanf("%d", &a[i][j]);
            bit[i][j] = (i + j) % 2 ? -a[i][j] : a[i][j];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int y = j + (j & -j);
            if (y <= m)
                bit[i][y] += bit[i][j];
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int x = i + (i & -i);
        if (x <= n)
        {
            for (int j = 1; j <= m; ++j)
                bit[x][j] += bit[i][j];
        }
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            int v;
            scanf("%d", &v);
            long long d = 1LL * v - a[x][y];
            add(x, y, (x + y) % 2 ? -d : d);
            a[x][y] = v;
        }
        else
        {
            int u, v;
            scanf("%d%d", &u, &v);
            long long s = query(u, v) - query(x - 1, v) - query(u, y - 1) + query(x - 1, y - 1);
            printf("%lld\n", (x + y) % 2 ? -s : s);
        }
    }
}
