#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
struct dsu
{
    int fa[N], sz[N];
    int find(int x)
    {
        return fa[x] == x ? x : fa[x] = find(fa[x]);
    }
    void read(int n, int m)
    {
        for (int i = 1; i <= n; ++i)
            fa[i] = i, sz[i] = 1;
        while (m--)
        {
            int x, y;
            cin >> x >> y;
            x = find(x);
            y = find(y);
            if (x == y)
                continue;
            if (sz[x] < sz[y])
                swap(x, y);
            fa[y] = x;
            sz[x] += sz[y];
        }
    }
} a, b;
int f[N], g[N];
map<pair<int, int>, int> cnt;
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    a.read(n, m);
    b.read(n, k);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x = a.find(i), y = b.find(i);
        int &z = cnt[{x, y}];
        ans += f[x] + g[y] - 2 * z;
        ++f[x];
        ++g[y];
        ++z;
    }
    cout << ans;
}
