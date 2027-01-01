#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], root[20], who[N], pos[N];
long long key[N];
bool before(int x, int y)
{
    if (key[x] != key[y])
        return key[x] < key[y];
    return x < y;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &key[i]);
        who[i] = pos[i] = i;
        int u = i, k = 0;
        while (root[k])
        {
            int v = root[k];
            root[k] = 0;
            if (before(v, u))
                swap(u, v);
            fa[v] = u;
            ++k;
        }
        root[k] = u;
    }
    while (q--)
    {
        int x, d;
        scanf("%d%d", &x, &d);
        key[x] -= d;
        int cnt = 0;
        while (fa[pos[x]])
        {
            int u = pos[x], v = fa[u], y = who[v];
            if (!before(x, y))
                break;
            swap(who[u], who[v]);
            swap(pos[x], pos[y]);
            ++cnt;
        }
        printf("%d %d\n", cnt, who[fa[pos[x]]]);
    }
}
