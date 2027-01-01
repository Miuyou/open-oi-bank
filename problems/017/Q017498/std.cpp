#include <bits/stdc++.h>
using namespace std;
const int V = 200000, N = 100010;
int a[N], b[N], tag[V * 4];
long long cnt[V * 4], sum[V * 4];
void put(int u, int l, int r, int v)
{
    long long t = 1LL * (r - l + 1) * v;
    cnt[u] += t;
    sum[u] += t * (l + r) / 2;
    tag[u] += v;
}
void push(int u, int l, int r)
{
    if (!tag[u])
        return;
    int m = (l + r) / 2;
    put(u * 2, l, m, tag[u]);
    put(u * 2 + 1, m + 1, r, tag[u]);
    tag[u] = 0;
}
void add(int u, int l, int r, int x, int y, int v)
{
    if (x <= l && r <= y)
    {
        put(u, l, r, v);
        return;
    }
    push(u, l, r);
    int m = (l + r) / 2;
    if (x <= m)
        add(u * 2, l, m, x, y, v);
    if (y > m)
        add(u * 2 + 1, m + 1, r, x, y, v);
    cnt[u] = cnt[u * 2] + cnt[u * 2 + 1];
    sum[u] = sum[u * 2] + sum[u * 2 + 1];
}
long long get(int u, int l, int r, long long k)
{
    if (!k)
        return 0;
    if (l == r)
        return k * l;
    push(u, l, r);
    int m = (l + r) / 2;
    if (cnt[u * 2] >= k)
        return get(u * 2, l, m, k);
    return sum[u * 2] + get(u * 2 + 1, m + 1, r, k - cnt[u * 2]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i];
        add(1, 1, V, a[i], b[i], 1);
    }
    while (q--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i;
            cin >> i;
            add(1, 1, V, a[i], b[i], -1);
            cin >> a[i] >> b[i];
            add(1, 1, V, a[i], b[i], 1);
        }
        else
        {
            long long k;
            cin >> k;
            cout << (cnt[1] < k ? -1 : get(1, 1, V, k)) << "\n";
        }
    }
}
