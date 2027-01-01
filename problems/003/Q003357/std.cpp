#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
vector<int> v[N];
int a[N], f[N], p[N];
long long g[N];
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
int main()
{
    int n, ans = 1;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        p[i] = i;
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    sort(p + 1, p + n + 1, cmp);
    long long cnt = n;
    for (int i = 1; i <= n; ++i)
    {
        int x = p[i];
        f[x] = g[x] = 1;
        for (int y : v[x])
        {
            if (a[y] >= a[x])
                continue;
            int len = f[x] + f[y];
            if (len > ans)
            {
                ans = len;
                cnt = g[x] * g[y];
            }
            else if (len == ans)
                cnt += g[x] * g[y];
            if (f[y] + 1 > f[x])
            {
                f[x] = f[y] + 1;
                g[x] = g[y];
            }
            else if (f[y] + 1 == f[x])
                g[x] += g[y];
        }
    }
    cout << ans << " " << cnt;
}
