#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int K = 18;
int root[N][K], son[N][K], key[N];
long long sum[N];
void put(int x, int u, int k)
{
    while (root[x][k])
    {
        int v = root[x][k];
        root[x][k] = 0;
        if (tie(key[v], v) < tie(key[u], u))
            swap(u, v);
        son[u][k] = v;
        sum[u] += sum[v];
        ++k;
    }
    root[x][k] = u;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            key[i] = y;
            sum[i] = y;
            put(x, i, 0);
        }
        else if (op == 2)
        {
            if (x == y)
                continue;
            for (int k = 0; k < K; ++k)
            {
                if (root[y][k])
                {
                    put(x, root[y][k], k);
                    root[y][k] = 0;
                }
            }
        }
        else
        {
            if (y >= K || !root[x][y])
            {
                printf("0 0\n");
                continue;
            }
            int u = root[x][y];
            printf("%d %lld\n", u, sum[u]);
            root[x][y] = 0;
            for (int k = 0; k < y; ++k)
                put(x, son[u][k], k);
        }
    }
}
