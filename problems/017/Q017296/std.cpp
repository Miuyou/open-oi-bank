#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
const long long inf = 1LL << 60;
struct gate
{
    int l, r, w;
};
vector<gate> v[510];
int z[N];
long long f[N], g[N], a[510];
int main()
{
    int n, m, L;
    cin >> n >> m >> L;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    int s = 2;
    z[1] = L;
    while (m--)
    {
        int x, l, r, w;
        cin >> x >> l >> r >> w;
        v[x].push_back({l, r, w});
        z[s++] = l;
        z[s++] = r;
    }
    sort(z, z + s);
    s = unique(z, z + s) - z;
    for (int j = 0; j < s; ++j)
        f[j] = a[1] * z[j];
    for (int i = 1; i < n; ++i)
    {
        fill(g, g + s, inf);
        for (auto e : v[i])
        {
            for (int j = 0; j < s; ++j)
                if (e.l <= z[j] && z[j] <= e.r)
                    g[j] = min(g[j], f[j] + e.w);
        }
        for (int j = 1; j < s; ++j)
            g[j] = min(g[j], g[j - 1] + a[i + 1] * (z[j] - z[j - 1]));
        copy(g, g + s, f);
    }
    cout << (f[s - 1] == inf ? -1 : f[s - 1]);
}
