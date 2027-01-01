#include <bits/stdc++.h>
using namespace std;
int fa[200010], sz[200010];
long long d[200010];
int get(int x)
{
    return x == fa[x] ? x : fa[x] = get(fa[x]);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    long long ans = 0;
    while (q--)
    {
        int x, y, w;
        cin >> x >> y >> w;
        x = get(x);
        y = get(y);
        if (x != y)
        {
            if (sz[x] > sz[y])
                swap(x, y);
            fa[x] = y;
            sz[y] += sz[x];
            d[y] = max({d[x], d[y], (d[x] + 1) / 2 + (d[y] + 1) / 2 + w});
            ans = max(ans, d[y]);
        }
        cout << ans << '\n';
    }
}
