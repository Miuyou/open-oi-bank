#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], w[N], last[N];
long long mx[N * 4], tag[N * 4];
void inc(int u, long long v)
{
    mx[u] += v;
    tag[u] += v;
}
void push(int u)
{
    if (tag[u])
    {
        inc(u * 2, tag[u]);
        inc(u * 2 + 1, tag[u]);
        tag[u] = 0;
    }
}
void add(int u, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        inc(u, v);
        return;
    }
    push(u);
    int m = (l + r) / 2;
    if (x <= m)
        add(u * 2, l, m, x, y, v);
    if (y > m)
        add(u * 2 + 1, m + 1, r, x, y, v);
    mx[u] = max(mx[u * 2], mx[u * 2 + 1]);
}
int get(int u, int l, int r, int i, long long b)
{
    if (l > i || mx[u] < b)
        return 0;
    if (l == r)
        return l;
    push(u);
    int m = (l + r) / 2;
    int x = get(u * 2 + 1, m + 1, r, i, b);
    if (x)
        return x;
    return get(u * 2, l, m, i, b);
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        long long b;
        cin >> b;
        int c = a[i];
        add(1, 1, n, last[c] + 1, i, w[c]);
        last[c] = i;
        int j = get(1, 1, n, i, b);
        cout << (j ? i - j + 1 : 0) << (i == n ? '\n' : ' ');
    }
}
