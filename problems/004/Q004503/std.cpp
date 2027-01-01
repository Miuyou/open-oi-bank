#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, q;
vector<int> g[N], big[N];
int got[N], sent[N], value[N];
int get(int x)
{
    int t = got[x];
    for (int y : big[x])
        t = max(t, sent[y]);
    return t ? value[t] : x;
}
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
    for (int i = 1; i <= q; ++i)
    {
        int x;
        scanf("%d", &x);
        value[i] = get(x);
        if ((int)g[x].size() > b)
            sent[x] = i;
        else
            for (int y : g[x])
                got[y] = i;
        printf("%d%c", value[i], i < q ? ' ' : '\n');
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", get(i), i < n ? ' ' : '\n');
}
