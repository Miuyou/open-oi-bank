#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int n, m, q, fa[N], sz[N], a[N], b[N], top, st[N];
int get(int x)
{
    while (x != fa[x])
        x = fa[x];
    return x;
}
void join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return;
    if (sz[x] > sz[y])
        swap(x, y);
    st[++top] = x;
    fa[x] = y;
    sz[y] += sz[x];
}
void back(int k)
{
    while (top > k)
    {
        int x = st[top--];
        sz[fa[x]] -= sz[x];
        fa[x] = x;
    }
}
vector<int> v[N * 4];
void add(int p, int l, int r, int x, int y, int i)
{
    if (x <= l && r <= y)
    {
        v[p].push_back(i);
        return;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        add(p * 2, l, mid, x, y, i);
    if (y > mid)
        add(p * 2 + 1, mid + 1, r, x, y, i);
}

void dfs(int p, int l, int r)
{
    int k = top;
    for (int i : v[p])
        join(a[i], b[i]);
    if (l == r)
        cout << n - top << ' ' << sz[get(1)] << '\n';
    else
    {
        int mid = (l + r) / 2;
        dfs(p * 2, l, mid);
        dfs(p * 2 + 1, mid + 1, r);
    }
    back(k);
}

int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 1, c; i <= m; ++i)
    {
        cin >> a[i] >> b[i] >> c;
        if (c > 1)
            add(1, 1, q, 1, c - 1, i);
        if (c < q)
            add(1, 1, q, c + 1, q, i);
    }
    dfs(1, 1, q);
}
