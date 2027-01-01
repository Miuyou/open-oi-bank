#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int key[N], sz[N], B;
long long sum[N];
vector<int> root[N], son[N];
void put(int x, int u, int k)
{
    while (root[x][k])
    {
        int v = root[x][k];
        root[x][k] = 0;
        if (key[u] > key[v])
            swap(u, v);
        son[u][k] = v;
        ++k;
    }
    root[x][k] = u;
}
void popMin(int x)
{
    int k = -1;
    for (int i = 0; i < B; ++i)
    {
        int v = root[x][i];
        if (v && (k < 0 || key[v] < key[root[x][k]]))
            k = i;
    }
    int u = root[x][k];
    root[x][k] = 0;
    --sz[x];
    sum[x] -= key[u];
    for (int i = 0; i < k; ++i)
        put(x, son[u][i], i);
}
void join(int x, int y)
{
    if (x == y)
        return;
    sz[x] += sz[y];
    sum[x] += sum[y];
    sz[y] = 0;
    sum[y] = 0;
    for (int i = 0; i < B; ++i)
    {
        if (root[y][i])
        {
            put(x, root[y][i], i);
            root[y][i] = 0;
        }
    }
}
int main()
{
    int n, q, k;
    cin >> n >> q >> k;
    while ((1 << B) <= 2 * k)
        ++B;
    for (int i = 1; i <= n; ++i)
        root[i].resize(B);
    for (int i = 1; i <= q; ++i)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            key[i] = y;
            son[i].resize(B);
            put(x, i, 0);
            ++sz[x];
            sum[x] += y;
        }
        else
            join(x, y);
        while (sz[x] > k)
            popMin(x);
        printf("%lld\n", sum[x]);
    }
}
