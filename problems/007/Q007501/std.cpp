#include <bits/stdc++.h>
using namespace std;
const int N = 50005, P = 998244353;
int n, k, a[N], b[N], last[N], c[9][9], sum[N * 4][9], tag[N * 4];
void add(int u, int d)
{
    int pw[9];
    pw[0] = 1;
    for (int i = 1; i <= k; ++i)
        pw[i] = 1LL * pw[i - 1] * d % P;
    for (int i = k; i >= 0; --i)
    {
        int v = 0;
        for (int j = 0; j <= i; ++j)
            v = (v + 1LL * c[i][j] * pw[i - j] % P * sum[u][j]) % P;
        sum[u][i] = v;
    }
    tag[u] += d;
}
void push(int u)
{
    if (!tag[u])
        return;
    add(u * 2, tag[u]);
    add(u * 2 + 1, tag[u]);
    tag[u] = 0;
}
void pull(int u)
{
    for (int i = 0; i <= k; ++i)
        sum[u][i] = (sum[u * 2][i] + sum[u * 2 + 1][i]) % P;
}
void insert(int u, int l, int r, int x, int w)
{
    if (l == r)
    {
        sum[u][0] = w;
        for (int i = 1; i <= k; ++i)
            sum[u][i] = 0;
        tag[u] = 0;
        return;
    }
    push(u);
    int mid = (l + r) / 2;
    if (x <= mid)
        insert(u * 2, l, mid, x, w);
    else
        insert(u * 2 + 1, mid + 1, r, x, w);
    pull(u);
}
void change(int u, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
    {
        add(u, 1);
        return;
    }
    push(u);
    int mid = (l + r) / 2;
    if (x <= mid)
        change(u * 2, l, mid, x, y);
    if (y > mid)
        change(u * 2 + 1, mid + 1, r, x, y);
    pull(u);
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        b[i] = a[i];
    }
    sort(b + 1, b + n + 1);
    int m = unique(b + 1, b + n + 1) - b - 1;
    for (int i = 1; i <= n; ++i)
        a[i] = lower_bound(b + 1, b + m + 1, a[i]) - b;
    for (int i = 0; i <= k; ++i)
    {
        c[i][0] = c[i][i] = 1;
        for (int j = 1; j < i; ++j)
            c[i][j] = (c[i - 1][j - 1] + c[i - 1][j]) % P;
    }
    int ans = 1;
    for (int i = 1; i <= n; ++i)
    {
        insert(1, 1, n, i, ans);
        change(1, 1, n, last[a[i]] + 1, i);
        last[a[i]] = i;
        ans = sum[1][k];
    }
    cout << ans << '\n';
    return 0;
}
