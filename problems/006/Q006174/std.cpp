#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, a[N], fa[N], sz[N], c[N];
long long f[N];
vector<int> d[N];
vector<int> v[N];
int u[N], w[N];
int get(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = get(fa[x]);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        ++c[a[i]];
        m = max(m, a[i]);
    }
    for (int i = 1; i <= m; ++i)
        for (int j = i; j <= m; j += i)
            d[j].push_back(i);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        u[i] = x;
        w[i] = y;
        for (int j : d[gcd(a[x], a[y])])
            v[j].push_back(i);
    }
    for (int i = m; i; --i)
    {
        for (int j = i; j <= m; j += i)
            f[i] += c[j];
        for (int t : v[i])
        {
            int x = u[t], y = w[t];
            fa[x] = x;
            fa[y] = y;
            sz[x] = sz[y] = 1;
        }
        for (int t : v[i])
        {
            int x = u[t], y = w[t];
            x = get(x);
            y = get(y);
            if (sz[x] < sz[y])
                swap(x, y);
            f[i] += 1LL * sz[x] * sz[y];
            fa[y] = x;
            sz[x] += sz[y];
        }
        for (int j = i + i; j <= m; j += i)
            f[i] -= f[j];
    }
    for (int i = 1; i <= m; ++i)
        cout << f[i] << " ";
}
