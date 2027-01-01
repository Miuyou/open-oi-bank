#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, u[N], v[N], deg[N];
void read()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d", &u[i], &v[i]);
        ++deg[u[i]];
        ++deg[v[i]];
    }
    for (int i = 1; i <= m; ++i)
        if (make_pair(deg[u[i]], u[i]) > make_pair(deg[v[i]], v[i]))
            swap(u[i], v[i]);
}
long long choose(int x)
{
    return 1LL * x * (x - 1) / 2;
}
vector<int> g[N], small[N], used;
int cnt[N];
long long ans[N];
bool less_than(int x, int y)
{
    if (deg[x] != deg[y])
        return deg[x] < deg[y];
    return x < y;
}
int main()
{
    read();
    for (int i = 1; i <= m; ++i)
    {
        g[u[i]].push_back(v[i]);
        g[v[i]].push_back(u[i]);
        small[v[i]].push_back(u[i]);
    }
    long long total = 0;
    for (int x = 1; x <= n; ++x)
    {
        used.clear();
        for (int y : small[x])
            for (int z : g[y])
                if (less_than(z, x))
                {
                    if (!cnt[z])
                        used.push_back(z);
                    ++cnt[z];
                }
        for (int z : used)
        {
            long long t = choose(cnt[z]);
            ans[x] += t;
            ans[z] += t;
            total += t;
        }
        for (int y : small[x])
            for (int z : g[y])
                if (less_than(z, x))
                    ans[y] += cnt[z] - 1;
        for (int z : used)
            cnt[z] = 0;
    }
    printf("%lld\n", total);
    for (int i = 1; i <= n; ++i)
        printf("%lld%c", ans[i], i < n ? ' ' : '\n');
}
