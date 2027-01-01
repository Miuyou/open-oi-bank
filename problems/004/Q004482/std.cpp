#include <bits/stdc++.h>
using namespace std;
struct Node
{
    int to[3], hit[3][3];
};
Node join(const Node &a, const Node &b)
{
    Node c = {};
    for (int i = 0; i < 3; ++i)
    {
        c.to[i] = b.to[a.to[i]];
        for (int j = 0; j < 3; ++j)
            c.hit[i][j] = a.hit[i][j] ? a.hit[i][j] : b.hit[a.to[i]][a.to[j]];
    }
    return c;
}
const int N = 50010;
Node a[N], f[16][N];
void build(int n)
{
    for (int k = 0; (1 << k) < n; ++k)
    {
        int d = 1 << k;
        for (int l = 0; l + d < n; l += 2 * d)
        {
            int m = l + d, r = min(n, l + 2 * d);
            f[k][m - 1] = a[m - 1];
            for (int i = m - 2; i >= l; --i)
                f[k][i] = join(a[i], f[k][i + 1]);
            f[k][m] = a[m];
            for (int i = m + 1; i < r; ++i)
                f[k][i] = join(f[k][i - 1], a[i]);
        }
    }
}
Node query(int l, int r)
{
    if (l == r)
        return a[l];
    int k = 31 - __builtin_clz(l ^ r);
    return join(f[k][l], f[k][r]);
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 0; i < n; ++i)
    {
        for (int &x : a[i].to)
        {
            scanf("%d", &x);
            --x;
        }
        for (int x = 0; x < 3; ++x)
            for (int y = 0; y < 3; ++y)
                if (a[i].to[x] == a[i].to[y])
                    a[i].hit[x][y] = i + 1;
    }
    build(n);
    while (q--)
    {
        int l, r, x, y;
        scanf("%d%d%d%d", &l, &r, &x, &y);
        printf("%d\n", query(l - 1, r - 1).hit[x - 1][y - 1]);
    }
}
