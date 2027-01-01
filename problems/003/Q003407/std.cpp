#include <bits/stdc++.h>
using namespace std;
struct Node
{
    long long cnt, sum[10];
} f[20][105][2];
bool vis[20][105][2];
int a[20], p;
Node dfs(int i, int r, bool start, bool lim)
{
    if (!i)
    {
        Node t = {};
        t.cnt = start && r == 0;
        return t;
    }
    if (!lim && vis[i][r][start])
        return f[i][r][start];
    Node ans = {};
    int hi = lim ? a[i] : 9;
    for (int d = 0; d <= hi; ++d)
    {
        bool ok = start || d != 0;
        Node t = dfs(i - 1, (r * 10 + d) % p, ok, lim && d == hi);
        ans.cnt += t.cnt;
        for (int j = 0; j < 10; ++j)
            ans.sum[j] += t.sum[j];
        if (ok)
            ans.sum[d] += t.cnt;
    }
    if (!lim)
    {
        vis[i][r][start] = 1;
        f[i][r][start] = ans;
    }
    return ans;
}
Node calc(long long x)
{
    int n = 0;
    do
    {
        a[++n] = x % 10;
        x /= 10;
    } while (x);
    return dfs(n, 0, 0, 1);
}
int main()
{
    long long l, r;
    cin >> l >> r >> p;
    Node x = calc(r), y = calc(l - 1);
    for (int i = 0; i < 10; ++i)
    {
        if (i)
            cout << ' ';
        cout << x.sum[i] - y.sum[i];
    }
}
