#include <bits/stdc++.h>
using namespace std;
bool on[200010];
int cnt[200010];
const int N = 200010;
int n, m, q;
vector<int> g[N], big[N];
int main()
{
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= m; ++i)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int b = sqrt(2 * m);
    for (int i = 1; i <= n; ++i)
        for (int j : g[i])
            if ((int)g[j].size() > b)
                big[i].push_back(j);
    int ans = 0;
    for (int i = 1; i <= q; ++i)
    {
        int x;
        scanf("%d", &x);
        int c = 0, w = on[x] ? -1 : 1;
        if ((int)g[x].size() > b)
            c = cnt[x];
        else
            for (int y : g[x])
                c += on[y];
        ans += w * c;
        on[x] = !on[x];
        for (int y : big[x])
            cnt[y] += w;
        printf("%d%c", ans, i < q ? ' ' : '\n');
    }
}
