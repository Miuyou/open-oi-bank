#include <bits/stdc++.h>
using namespace std;
const int N = 600000 + 10;
vector<int> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
void ban(int x, int y)
{
    v[x].push_back(y ^ 1);
    v[y].push_back(x ^ 1);
}
bool solve(int n)
{
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[2 * i] == id[2 * i + 1])
            return false;
    }
    return true;
}
int value(int x)
{
    return id[2 * x + 1] < id[2 * x];
}
int tot, seg[2][400010];
void build(int b, int p, int l, int r)
{
    if (l == r)
    {
        seg[b][p] = 2 * l + b;
        return;
    }
    int mid = (l + r) / 2;
    build(b, p * 2, l, mid);
    build(b, p * 2 + 1, mid + 1, r);
    int z = 2 * (++tot) + 1;
    seg[b][p] = z;
    ban(seg[b][p * 2], z ^ 1);
    ban(seg[b][p * 2 + 1], z ^ 1);
}
void add(int b, int p, int l, int r, int L, int R, int x)
{
    if (L <= l && r <= R)
    {
        ban(x, seg[b][p]);
        return;
    }
    int mid = (l + r) / 2;
    if (L <= mid)
        add(b, p * 2, l, mid, L, R, x);
    if (R > mid)
        add(b, p * 2 + 1, mid + 1, r, L, R, x);
}
int main()
{
    int n, m;
    cin >> n >> m;
    tot = n;
    build(0, 1, 1, n);
    build(1, 1, 1, n);
    for (int i = 1; i <= m; ++i)
    {
        int x, a, l, r, b;
        scanf("%d%d%d%d%d", &x, &a, &l, &r, &b);
        add(b ^ 1, 1, 1, n, l, r, 2 * x + a);
    }
    if (!solve(tot))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d", value(i));
}
