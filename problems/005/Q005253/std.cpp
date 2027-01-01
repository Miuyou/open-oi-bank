#include <bits/stdc++.h>
using namespace std;
const int N = 100010, V = 30;
int a[N], L, R, b, c;
unsigned char f[N * 4][V + 1];
bool tag[N * 4];
void push(int x)
{
    if (!tag[x])
        return;
    for (int y : {x * 2, x * 2 + 1})
    {
        for (int j = 1; j <= V; ++j)
            f[y][j] = f[x][f[y][j]];
        tag[y] = 1;
    }
    for (int j = 1; j <= V; ++j)
        f[x][j] = j;
    tag[x] = 0;
}
void update(int x, int l, int r)
{
    if (L <= l && r <= R)
    {
        for (int j = 1; j <= V; ++j)
            if (f[x][j] == b)
                f[x][j] = c;
        tag[x] = 1;
        return;
    }
    int m = (l + r) / 2;
    push(x);
    if (L <= m)
        update(x * 2, l, m);
    if (R > m)
        update(x * 2 + 1, m + 1, r);
}
void dfs(int x, int l, int r)
{
    if (l == r)
    {
        a[l] = f[x][a[l]];
        return;
    }
    int mid = (l + r) / 2;
    push(x);
    dfs(x * 2, l, mid);
    dfs(x * 2 + 1, mid + 1, r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= 4 * n; ++i)
        for (int j = 1; j <= V; ++j)
            f[i][j] = j;
    while (q--)
    {
        cin >> L >> R >> b >> c;
        update(1, 1, n);
    }
    dfs(1, 1, n);
    for (int i = 1; i <= n; ++i)
        printf("%d%c", a[i], i == n ? '\n' : ' ');
}
