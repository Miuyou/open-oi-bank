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
int mark[N];
vector<int> g[N];
int main()
{
    read();
    for (int i = 1; i <= m; ++i)
        g[u[i]].push_back(v[i]);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += choose(deg[i]);
        for (int j : g[i])
            mark[j] = i;
        for (int j : g[i])
            for (int k : g[j])
                if (mark[k] == i)
                    ans -= 3;
    }
    cout << ans;
}
