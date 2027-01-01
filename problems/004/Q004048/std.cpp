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
int low[N], save[N], top, cnt;
struct Record
{
    int y, old;
} hist[N];
long long ans;
void join(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    hist[++top] = {y, low[x]};
    fa[y] = x;
    sz[x] += sz[y];
    ans -= max(low[x], low[y]);
    low[x] = min(low[x], low[y]);
}
void undo()
{
    auto [y, v] = hist[top--];
    int x = fa[y];
    fa[y] = y;
    sz[x] -= sz[y];
    low[x] = v;
    ans += max(low[x], low[y]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    init(n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &low[i]);
        ans += low[i];
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d", &x, &y);
            join(x, y);
        }
        if (op == 2)
            save[++cnt] = top;
        if (op == 3)
        {
            while (top > save[cnt])
                undo();
            --cnt;
        }
        if (op == 4)
            printf("%lld\n", ans);
    }
}
