#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int n, a[N], pos[N], id[N], tmp[N], bit[N];
long long ans[N];
void add(int x, int d)
{
    for (int i = x; i <= n; i += i & -i)
        bit[i] += d;
}
int query(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += bit[i];
    return s;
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
        int u = id[j];
        while (i <= mid && pos[id[i]] < pos[u])
            add(a[pos[id[i++]]], 1);
        ans[u] += i - l - query(a[pos[u]]);
    }
    for (int j = l; j < i; ++j)
        add(a[pos[id[j]]], -1);
    i = mid;
    for (int j = r; j > mid; --j)
    {
        int u = id[j];
        while (i >= l && pos[id[i]] > pos[u])
            add(a[pos[id[i--]]], 1);
        ans[u] += query(a[pos[u]] - 1);
    }
    for (int j = i + 1; j <= mid; ++j)
        add(a[pos[id[j]]], -1);
    i = l;
    int j = mid + 1;
    for (int k = l; k <= r; ++k)
    {
        if (j > r || (i <= mid && pos[id[i]] < pos[id[j]]))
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
        scanf("%d", &a[i]);
    for (int i = n; i >= 1; --i)
    {
        scanf("%d", &pos[i]);
        id[i] = i;
    }
    solve(1, n);
    for (int i = 1; i <= n; ++i)
        ans[i] += ans[i - 1];
    for (int i = n; i >= 1; --i)
        printf("%lld\n", ans[i]);
}
