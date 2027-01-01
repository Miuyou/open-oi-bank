#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> pos[N];
int fa[N], sz[N];
long long ans[N];
int root(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = root(fa[x]);
}
long long join(int x, int y)
{
    x = root(x);
    y = root(y);
    if (x == y)
        return 0;
    if (sz[x] < sz[y])
        swap(x, y);
    long long v = 1LL * sz[x] * sz[y];
    fa[y] = x;
    sz[x] += sz[y];
    return v;
}
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        pos[x].push_back(i);
        fa[i] = i;
        sz[i] = 1;
        m = max(m, x);
    }
    for (int d = m; d >= 1; --d)
    {
        int p = 0;
        for (int x = d; x <= m; x += d)
        {
            for (int i : pos[x])
            {
                if (!p)
                    p = i;
                else
                    ans[d] += join(p, i);
            }
        }
    }
    while (q--)
    {
        int d;
        cin >> d;
        cout << ans[d] << "\n";
    }
}
