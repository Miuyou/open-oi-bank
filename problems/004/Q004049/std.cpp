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
bool readEdge()
{
    int x, y;
    scanf("%d%d", &x, &y);
    x = find(x);
    y = find(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    hist[++top] = y;
    return true;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    init(n);
    while (m--)
        readEdge();
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
            readEdge();
        else
        {
            int k, cur = top, first = 0;
            scanf("%d", &k);
            for (int i = 1; i <= k; ++i)
                if (!readEdge() && !first)
                    first = i;
            printf("%d %d\n", top - cur, first);
            while (top > cur)
            {
                int y = hist[top--];
                sz[fa[y]] -= sz[y];
                fa[y] = y;
            }
        }
    }
}
