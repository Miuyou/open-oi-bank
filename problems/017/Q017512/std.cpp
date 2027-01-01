#include <bits/stdc++.h>
using namespace std;
const int N = 100010, K = 17, mod = 998244353;
struct mat
{
    int a, b, c, d;
    mat operator*(const mat &y) const
    {
        mat z;
        z.a = (1LL * a * y.a + 1LL * b * y.c) % mod;
        z.b = (1LL * a * y.b + 1LL * b * y.d) % mod;
        z.c = (1LL * c * y.a + 1LL * d * y.c) % mod;
        z.d = (1LL * c * y.b + 1LL * d * y.d) % mod;
        return z;
    }
};
mat up[N][K], down[N][K];
int fa[N][K], dep[N];
char s[N];
int query(int x, int y)
{
    mat l = {1, 0, 0, 1}, r = l;
    auto left = [&](int j)
    {
        l = l * up[x][j];
        x = fa[x][j];
    };
    auto right = [&](int j)
    {
        r = down[y][j] * r;
        y = fa[y][j];
    };
    for (int j = K - 1; j >= 0; --j)
    {
        if (dep[x] - dep[y] >= (1 << j))
            left(j);
        if (dep[y] - dep[x] >= (1 << j))
            right(j);
    }
    if (x != y)
    {
        for (int j = K - 1; j >= 0; --j)
        {
            if (fa[x][j] != fa[y][j])
            {
                left(j);
                right(j);
            }
        }
        left(0);
        right(0);
    }
    return (l * up[x][0] * r).a;
}
int main()
{
    int n, q;
    cin >> n >> q >> (s + 1);
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cin >> fa[i][0];
        dep[i] = dep[fa[i][0]] + 1;
        up[i][0] = down[i][0] = {1, s[i] != 'B', s[i] != 'A', 0};
        for (int j = 1; (1 << j) < dep[i]; ++j)
        {
            int w = fa[i][j - 1];
            fa[i][j] = fa[w][j - 1];
            up[i][j] = up[i][j - 1] * up[w][j - 1];
            down[i][j] = down[w][j - 1] * down[i][j - 1];
        }
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        cout << query(x, y) << "\n";
    }
}
