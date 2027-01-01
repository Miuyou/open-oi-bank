#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], b[N], p[N], sz[N], x[N], y[N], cnt;
long long ans;
int find(int u)
{
    return p[u] == u ? u : p[u] = find(p[u]);
}
void join(int u, int v)
{
    u = find(u);
    v = find(v);
    if (u == v)
        return;
    if (sz[u] < sz[v])
        swap(u, v);
    p[v] = u;
    ans += 1LL * sz[u] * sz[v];
    sz[u] += sz[v];
    --cnt;
}
int main()
{
    int n;
    cin >> n;
    cnt = n;
    map<pair<int, int>, int> mp;
    long long t = 0;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        p[i] = i;
        sz[i] = 1;
        t += mp[{a[i], b[i]}]++;
        if (x[a[i]])
            join(i, x[a[i]]);
        else
            x[a[i]] = i;
        if (y[b[i]])
            join(i, y[b[i]]);
        else
            y[b[i]] = i;
    }
    cout << mp.size() << " " << t << "\n"
         << cnt << " " << ans << "\n";
}
