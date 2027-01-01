#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], w[N], fa[N], sz[N], first[N];
long long f[N][2];
vector<int> e[N];
int find(int x)
{
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        e[x].push_back(y);
        e[y].push_back(x);
    }
    for (int i = n; i; --i)
    {
        int u = p[i], a = u;
        fa[u] = u;
        sz[u] = 1;
        f[u][1] = w[u];
        for (int y : e[u])
        {
            if (!fa[y])
                continue;
            int b = find(y), v = first[b];
            f[u][0] += max(f[v][0], f[v][1]);
            f[u][1] += f[v][0];
            if (sz[a] < sz[b])
                swap(a, b);
            fa[b] = a;
            sz[a] += sz[b];
        }
        first[a] = u;
    }
    cout << max(f[p[1]][0], f[p[1]][1]);
}
