#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], sz[N], a[N], b[N];
long long ans[N];
vector<int> v[N];
int get(int x)
{
    while (fa[x] != x)
        x = fa[x];
    return x;
}
void dfs(int i)
{
    for (int j : v[i])
    {
        int x = get(a[j]), y = get(b[j]);
        ans[j] = ans[i];
        if (x == y)
        {
            dfs(j);
            continue;
        }
        if (sz[x] > sz[y])
            swap(x, y);
        ans[j] += 1LL * sz[x] * sz[y];
        fa[x] = y;
        sz[y] += sz[x];
        dfs(j);
        fa[x] = x;
        sz[y] -= sz[x];
    }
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
    for (int i = 1; i <= q; ++i)
    {
        int p;
        cin >> p >> a[i] >> b[i];
        v[p].push_back(i);
    }
    dfs(0);
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
