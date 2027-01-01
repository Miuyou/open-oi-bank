#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int n, a[N], b[N], id[N];
long long w[N], f[N], bit[N];
void add(int x, long long v)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] = max(bit[i], v);
}
void reset(int x)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] = 0;
}
long long query(int x)
{
    long long v = 0;
    for (int i = x; i; i -= i & -i)
        v = max(v, bit[i]);
    return v;
}
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    for (int i = l; i <= r; ++i)
        id[i] = i;
    sort(id + l, id + mid + 1, cmp);
    sort(id + mid + 1, id + r + 1, cmp);
    int i = l;
    for (int j = mid + 1; j <= r; ++j)
    {
        int v = id[j];
        while (i <= mid && a[id[i]] < a[v])
        {
            int u = id[i++];
            add(b[u], f[u]);
        }
        f[v] = max(f[v], w[v] + query(b[v]));
    }
    for (int j = l; j < i; ++j)
        reset(b[id[j]]);
    solve(mid + 1, r);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%lld", &a[i], &b[i], &w[i]);
        f[i] = w[i];
    }
    solve(1, n);
    cout << *max_element(f + 1, f + n + 1) << "\n";
}
