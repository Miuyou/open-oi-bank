#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N][18], dep[N];
long long s[N];
int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    for (int i = 17; i >= 0; --i)
        if (dep[fa[x][i]] >= dep[y])
            x = fa[x][i];
    if (x == y)
        return x;
    for (int i = 17; i >= 0; --i)
        if (fa[x][i] != fa[y][i])
        {
            x = fa[x][i];
            y = fa[y][i];
        }
    return fa[x][0];
}
int main()
{
    int q, a = 1, b = 1;
    cin >> q;
    dep[1] = 1;
    long long ans = 0;
    for (int i = 2; i <= q + 1; ++i)
    {
        int p, w;
        cin >> p >> w;
        fa[i][0] = p;
        dep[i] = dep[p] + 1;
        s[i] = s[p] + w;
        for (int j = 1; j < 18; ++j)
            fa[i][j] = fa[fa[i][j - 1]][j - 1];
        long long x = s[a] + s[i] - 2 * s[lca(a, i)], y = s[b] + s[i] - 2 * s[lca(b, i)];
        if (x > ans && x >= y)
        {
            ans = x;
            b = i;
        }
        else if (y > ans)
        {
            ans = y;
            a = i;
        }
        cout << ans << '\n';
    }
}
