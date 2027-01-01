#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], head[N], tail[N], pre[N], nxt[N];
void transfer(int x, int y)
{
    int a = pre[x], b = nxt[x];
    if (a)
        nxt[a] = b;
    else
        head[fa[x]] = b;
    if (b)
        pre[b] = a;
    fa[x] = y;
    pre[x] = 0;
    nxt[x] = head[y];
    if (head[y])
        pre[head[y]] = x;
    head[y] = x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int p;
        scanf("%d", &p);
        fa[i] = p;
        pre[i] = tail[p];
        if (tail[p])
            nxt[tail[p]] = i;
        else
            head[p] = i;
        tail[p] = i;
    }
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int y;
            scanf("%d", &y);
            transfer(x, y);
        }
        else
            printf("%d %d %d\n", fa[x], head[x], nxt[x]);
    }
}
