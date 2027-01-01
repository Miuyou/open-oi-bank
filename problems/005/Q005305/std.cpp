#include <bits/stdc++.h>
using namespace std;
const int N = 200010, K = 19;
int rt[N][K], son[N], nxt[N], sz[N], fa[N], c[N], w[N];
void add(int p, int i, int x)
{
    while (rt[p][i])
    {
        int y = rt[p][i];
        rt[p][i] = 0;
        if (w[x] > w[y])
            swap(x, y);
        nxt[y] = son[x];
        son[x] = y;
        ++i;
    }
    rt[p][i] = x;
}
int pop(int p)
{
    int k = -1;
    for (int i = 0; i < K; ++i)
        if (rt[p][i] && (k < 0 || w[rt[p][i]] < w[rt[p][k]]))
            k = i;
    int x = rt[p][k];
    rt[p][k] = 0;
    for (int y = son[x]; y;)
    {
        int z = nxt[y];
        add(p, --k, y);
        y = z;
    }
    --sz[p];
    return w[x];
}
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        cin >> fa[i] >> c[i] >> w[i];
    for (int i = n; i >= 1; --i)
    {
        add(i, 0, i);
        ++sz[i];
        ans += w[i];
        while (sz[i] > c[i])
            ans -= pop(i);
        int p = fa[i];
        if (p)
        {
            sz[p] += sz[i];
            for (int j = 0; j < K; ++j)
                if (rt[i][j])
                    add(p, j, rt[i][j]);
        }
    }
    cout << ans << '\n';
}
