#include <bits/stdc++.h>
using namespace std;
const int N = 1024 + 10;
int n, m, h = 1, w = 1;
using Info = int;
Info join(Info x, Info y)
{
    return x + y;
}
Info a[N][N];
void build()
{
    for (int i = h; i < 2 * h; ++i)
    {
        for (int j = w - 1; j; --j)
            a[i][j] = join(a[i][j * 2], a[i][j * 2 + 1]);
    }
    for (int i = h - 1; i; --i)
    {
        for (int j = 1; j < 2 * w; ++j)
            a[i][j] = join(a[i * 2][j], a[i * 2 + 1][j]);
    }
}
void modify(int x, int y, Info v)
{
    x += h - 1;
    y += w - 1;
    a[x][y] = v;
    for (int i = x; i; i >>= 1)
    {
        if (i < h)
            a[i][y] = join(a[i * 2][y], a[i * 2 + 1][y]);
        for (int j = y / 2; j; j >>= 1)
            a[i][j] = join(a[i][j * 2], a[i][j * 2 + 1]);
    }
}
Info col(int i, int l, int r)
{
    Info v = 0;
    for (l += w - 1, r += w; l < r; l >>= 1, r >>= 1)
    {
        if (l & 1)
            v = join(v, a[i][l++]);
        if (r & 1)
            v = join(v, a[i][--r]);
    }
    return v;
}
Info query(int x, int y, int u, int v)
{
    Info ans = 0;
    for (x += h - 1, u += h; x < u; x >>= 1, u >>= 1)
    {
        if (x & 1)
            ans = join(ans, col(x++, y, v));
        if (u & 1)
            ans = join(ans, col(--u, y, v));
    }
    return ans;
}
int main()
{
    int q;
    cin >> n >> m >> q;
    while (h < n)
        h *= 2;
    while (w < m)
        w *= 2;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            int v;
            scanf("%d", &v);
            a[h + i - 1][w + j - 1] = v;
        }
    }
    build();
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            modify(x, y, 1 - a[h + x - 1][w + y - 1]);
        }
        else
        {
            int u, v;
            scanf("%d%d", &u, &v);
            int k;
            scanf("%d", &k);
            if (query(x, y, u, v) < k)
            {
                printf("0 0\n");
                continue;
            }
            k += query(1, y, x - 1, v);
            int i = 1;
            while (i < h)
            {
                int c = col(i * 2, y, v);
                i *= 2;
                if (k > c)
                {
                    k -= c;
                    ++i;
                }
            }
            k += col(i, 1, y - 1);
            int j = 1;
            while (j < w)
            {
                int c = a[i][j * 2];
                j *= 2;
                if (k > c)
                {
                    k -= c;
                    ++j;
                }
            }
            printf("%d %d\n", i - h + 1, j - w + 1);
        }
    }
}
