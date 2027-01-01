#include <bits/stdc++.h>
using namespace std;
const int N = 500000 + 10;
int n, a[N], w[N], l1[N], l2[N], r1[N], r2[N], p[N], q[N];
bool better(int x, int y)
{
    if (a[x] != a[y])
        return a[x] > a[y];
    return x < y;
}
void work(int start, int end, int step, int f[], int g[])
{
    int t = 0, s = 0;
    for (int i = start; i != end; i += step)
    {
        f[i] = g[i] = end;
        while (s && better(i, q[s]))
            g[q[s--]] = i;
        int k = t;
        while (t && better(i, p[t]))
            f[p[t--]] = i;
        for (int j = t + 1; j <= k; ++j)
            q[++s] = p[j];
        p[++t] = i;
    }
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &w[i]);
    work(1, n + 1, 1, r1, r2);
    work(n, 0, -1, l1, l2);
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long cnt = 1LL * (l1[i] - l2[i]) * (r1[i] - i) + 1LL * (i - l1[i]) * (r2[i] - r1[i]);
        ans += cnt * w[i];
    }
    cout << ans;
}
