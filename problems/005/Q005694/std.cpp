#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
const long long inf = 1LL << 60;
int n, b[N], d[N];
long long f[N], g[N];
queue<int> q;
long long work(int x, int t)
{
    long long a = t ? -inf : f[x], c = t ? g[x] : -inf;
    for (int i = b[x]; i != x; i = b[i])
    {
        d[i] = 0;
        long long tmp = max(a, c) + f[i];
        c = a + g[i];
        a = tmp;
    }
    return t ? a : max(a, c);
}
int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%d", &g[i], &b[i]);
        ++d[b[i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q.push(i);
    while (!q.empty())
    {
        int x = q.front(), y = b[x];
        q.pop();
        f[y] += max(f[x], g[x]);
        g[y] += f[x];
        if (!--d[y])
            q.push(y);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            ans += max(work(i, 0), work(i, 1));
        }
    cout << ans;
}
