#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
using Best = pair<int, int>;
int n, p[N], h[N], w[N], id[N], tmp[N];
Best ans[N], bit[N];
void add(int x, Best v)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] = max(bit[i], v);
}
void reset(int x)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] = {0, 0};
}
Best query(int x)
{
    Best v = {0, 0};
    for (int i = x; i; i -= i & -i)
        v = max(v, bit[i]);
    return v;
}
void solve(int l, int r)
{
    if (l == r)
        return;
    int mid = (l + r) / 2;
    solve(l, mid);
    solve(mid + 1, r);
    int i = l;
    for (int j = mid + 1; j <= r; ++j)
    {
        int v = id[j];
        while (i <= mid && p[id[i]] < p[v])
        {
            int u = id[i++];
            add(h[u], {w[u], -u});
        }
        ans[v] = max(ans[v], query(h[v]));
    }
    for (int j = l; j < i; ++j)
        reset(h[id[j]]);
    i = l;
    int j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && p[id[i]] <= p[id[j]]))
            tmp[k] = id[i++];
        else
            tmp[k] = id[j++];
    }
    for (int k = l; k <= r; ++k)
        id[k] = tmp[k];
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d%d", &p[i], &h[i], &w[i]);
        h[i] = n + 1 - h[i];
        id[i] = i;
    }
    solve(1, n);
    for (int i = 1; i <= n; ++i)
        printf("%d\n", -ans[i].second);
}
