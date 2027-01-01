#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], k[N], sum[N * 4];
vector<int> pos[N];
void change(int u, int l, int r, int p, int v)
{
    if (l == r)
    {
        sum[u] = v;
        return;
    }
    int mid = (l + r) / 2;
    if (p <= mid)
        change(u * 2, l, mid, p, v);
    else
        change(u * 2 + 1, mid + 1, r, p, v);
    sum[u] = sum[u * 2] + sum[u * 2 + 1];
}
int findpos(int u, int l, int r, int t)
{
    if (l == r)
        return l;
    int mid = (l + r) / 2, x = sum[u * 2 + 1];
    if (x >= t)
        return findpos(u * 2 + 1, mid + 1, r, t);
    return findpos(u * 2, l, mid, t - x);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> k[i];
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c = a[i];
        if (!pos[c].empty())
            change(1, 1, n, pos[c].back(), 0);
        pos[c].push_back(i);
        change(1, 1, n, i, 1);
        if (sum[1] <= k[c])
            continue;
        int p = findpos(1, 1, n, k[c] + 1);
        ans += upper_bound(pos[c].begin(), pos[c].end(), p) - pos[c].begin();
    }
    cout << ans;
}
