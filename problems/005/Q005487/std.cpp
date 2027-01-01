#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];

const int mod = 998244353;
struct node
{
    long long x, c;
} f[N], ans[N];
int a[N];
node join(node u, node w)
{
    return {u.x + w.x, u.c * w.c % mod};
}
node pick(node u)
{
    if (u.x < 0)
        return {0, 1};
    if (!u.x)
        u.c = (u.c + 1) % mod;
    return u;
}
void dfs(int x, int p)
{
    f[x] = {a[x], 1};
    for (int y : v[x])
        if (y != p)
        {
            dfs(y, x);
            f[x] = join(f[x], pick(f[y]));
        }
}
void work(int x, int p, node u)
{
    int k = v[x].size();
    vector<node> s(k + 1);
    s[0] = join({a[x], 1}, u);
    for (int i = 0; i < k; ++i)
    {
        int y = v[x][i];
        s[i + 1] = y == p ? s[i] : join(s[i], pick(f[y]));
    }
    ans[x] = s[k];
    node z = {0, 1};
    for (int i = k - 1; i >= 0; --i)
    {
        int y = v[x][i];
        if (y == p)
            continue;
        work(y, x, pick(join(s[i], z)));
        z = join(z, pick(f[y]));
    }
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    work(1, 0, {0, 1});
    for (int i = 1; i <= n; ++i)
        cout << ans[i].x << ' ' << ans[i].c << '\n';
}
