#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], sz[N];
int find(int x)
{
    while (fa[x] != x)
        x = fa[x];
    return x;
}
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int hist[N], top;
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    while (q--)
    {
        int op, x, y;
        scanf("%d", &op);
        if (op == 2)
        {
            int v = hist[top--];
            if (v)
            {
                sz[fa[v]] -= sz[v];
                fa[v] = v;
            }
            continue;
        }
        scanf("%d%d", &x, &y);
        x = find(x);
        y = find(y);
        if (op == 1)
        {
            if (x == y)
                hist[++top] = 0;
            else
            {
                if (sz[x] < sz[y])
                    swap(x, y);
                fa[y] = x;
                sz[x] += sz[y];
                hist[++top] = y;
            }
        }
        if (op == 3)
            printf("%d\n", sz[x] + (x == y ? 0 : sz[y]));
    }
}
