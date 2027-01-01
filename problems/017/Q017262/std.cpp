#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct edge
{
    int x, y, t;
    bool operator<(const edge &u) const
    {
        return t < u.t;
    }
} e[N];
int p[N], sz[N], id[N], l[N * 2], r[N * 2];
long long s[N * 2], f[N * 2];
int find(int x)
{
    return x == p[x] ? x : p[x] = find(p[x]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        p[i] = id[i] = i;
        sz[i] = 1;
    }
    for (int i = 1; i < n; ++i)
        cin >> e[i].x >> e[i].y >> e[i].t;
    sort(e + 1, e + n);
    for (int i = 1; i < n; ++i)
    {
        int x = find(e[i].x), y = find(e[i].y), z = n + i;
        if (sz[x] < sz[y])
            swap(x, y);
        l[z] = id[x];
        r[z] = id[y];
        s[z] = s[l[z]] + s[r[z]];
        p[y] = x;
        sz[x] += sz[y];
        id[x] = z;
    }
    for (int z = 2 * n - 1; z > n; --z)
    {
        int x = l[z], y = r[z], t = e[z - n].t;
        f[x] = f[z] + s[y] * t;
        f[y] = f[z] + s[x] * t;
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << " ";
}
