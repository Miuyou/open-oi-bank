#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int K = 19;
int root[K], son[N][K], fa[N], degree[N], key[N], who[N], pos[N];
int put(int u, int k)
{
    int cnt = 0;
    while (root[k])
    {
        int v = root[k];
        root[k] = 0;
        int x = who[u], y = who[v];
        if (tie(key[x], x) > tie(key[y], y))
            swap(u, v);
        son[u][k] = v;
        fa[v] = u;
        ++degree[u];
        ++cnt;
        ++k;
    }
    root[k] = u;
    return cnt;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, t;
        scanf("%d%d", &op, &t);
        if (op == 1)
        {
            who[i] = pos[i] = i;
            key[i] = t;
            put(i, 0);
            continue;
        }
        int moves = 0, links = 0;
        while (fa[pos[t]])
        {
            int u = pos[t], v = fa[u], x = who[v];
            swap(who[u], who[v]);
            swap(pos[t], pos[x]);
            ++moves;
        }
        int u = pos[t], k = degree[u];
        root[k] = 0;
        for (int j = 0; j < k; ++j)
        {
            int v = son[u][j];
            fa[v] = 0;
            links += put(v, j);
        }
        printf("%d %d\n", moves, links);
    }
}
