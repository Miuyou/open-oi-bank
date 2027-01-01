#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int a[N], cnt[N], f[N * 2];
bool mark[N];
void collect(int u, int d, int len, vector<int> &v)
{
    for (int i = 1; i <= len; ++i)
    {
        int x = a[u + d * (i - 1)];
        ++cnt[x];
        if (2 * cnt[x] >= i && !mark[x])
        {
            v.push_back(x);
            mark[x] = true;
        }
    }
    for (int i = 0; i < len; ++i)
        cnt[a[u + d * i]] = 0;
}
long long count_cross(int l, int r, int x)
{
    int m = (l + r) / 2, len = r - l + 1, s = 0;
    for (int i = m + 1; i <= r; ++i)
    {
        s += a[i] == x ? 1 : -1;
        ++f[N + s];
    }
    for (int i = len; i >= -len; --i)
        f[N + i] += f[N + i + 1];
    s = 0;
    long long ans = 0;
    for (int i = m; i >= l; --i)
    {
        s += a[i] == x ? 1 : -1;
        ans += f[N - s];
    }
    for (int i = -len; i <= len; ++i)
        f[N + i] = 0;
    return ans;
}
long long tied(int l, int r, int y)
{
    int m = (l + r) / 2, x = a[m], s = 0, end = m;
    if (!y || x == y)
        return 0;
    for (int i = m + 1; i <= r; ++i)
    {
        if (a[i] != x && a[i] != y)
            break;
        s += a[i] == x ? 1 : -1;
        ++f[N + s];
        end = i;
    }
    long long ans = 0;
    s = 0;
    for (int i = m; i >= l; --i)
    {
        if (a[i] != x && a[i] != y)
            break;
        s += a[i] == x ? 1 : -1;
        ans += f[N - s];
    }
    for (int i = m - end; i <= end - m; ++i)
        f[N + i] = 0;
    return ans;
}
long long both(int l, int r)
{
    int m = (l + r) / 2, x = a[m], u = 0, v = 0;
    for (int i = m - 1; i >= l; --i)
        if (a[i] != x)
        {
            u = a[i];
            break;
        }
    for (int i = m + 1; i <= r; ++i)
        if (a[i] != x)
        {
            v = a[i];
            break;
        }
    long long ans = tied(l, r, u);
    if (u != v)
        ans += tied(l, r, v);
    return ans;
}
long long solve(int l, int r)
{
    if (l == r)
        return 1;
    int m = (l + r) / 2;
    long long ans = solve(l, m) + solve(m + 1, r);
    vector<int> v;
    collect(m, -1, m - l + 1, v);
    collect(m + 1, 1, r - m, v);
    for (int x : v)
    {
        ans += count_cross(l, r, x);
        mark[x] = false;
    }
    return ans - both(l, r);
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    cout << solve(1, n);
}
