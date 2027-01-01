#include <bits/stdc++.h>
using namespace std;
const int N = 100010, mod = 998244353;
int n, tot;
vector<int> v[N], c;
map<vector<int>, int> id;
long long f[N];
int size(int x, int p)
{
    int z = 1, t = 0;
    for (int y : v[x])
        if (y != p)
        {
            int k = size(y, x);
            z += k;
            t = max(t, k);
        }
    if (max(t, n - z) * 2 <= n)
        c.push_back(x);
    return z;
}
int dfs(int x, int p)
{
    vector<int> b;
    f[x] = 1;
    for (int y : v[x])
        if (y != p)
        {
            b.push_back(dfs(y, x));
            f[x] = f[x] * f[y] % mod;
        }
    sort(b.begin(), b.end());
    int k = 0;
    for (int i = 0; i < (int)b.size(); ++i)
    {
        if (i && b[i] == b[i - 1])
            ++k;
        else
            k = 1;
        f[x] = f[x] * k % mod;
    }
    int &z = id[b];
    if (!z)
        z = ++tot;
    return z;
}
void read()
{
    c.clear();
    for (int i = 1; i <= n; ++i)
        v[i].clear();
    for (int i = 1, x, y; i < n; ++i)
    {
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
    size(1, 0);
}
int main()
{
    cin >> n;
    read();
    int z = dfs(c[0], 0);
    read();
    long long ans = 0;
    for (int x : c)
        if (dfs(x, 0) == z)
            ans = (ans + f[x]) % mod;
    cout << ans;
}
