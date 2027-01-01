#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], h[N], son[N], p[N], ans[N];
long long f[N];
vector<int> v[N];
void update(int x, int j)
{
    int i = ans[x];
    long long u = f[p[x] + i], w = f[p[x] + j];
    if (w > u || (w == u && j < i))
        ans[x] = j;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        if (x)
            v[x].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int x = n; x >= 1; --x)
    {
        for (int y : v[x])
            if (h[y] > h[son[x]])
                son[x] = y;
        h[x] = h[son[x]] + 1;
    }
    int tot = 0;
    for (int x = 1; x <= n; ++x)
    {
        if (!p[x])
        {
            p[x] = tot + 1;
            tot += h[x];
        }
        if (son[x])
            p[son[x]] = p[x] + 1;
    }
    for (int x = n; x >= 1; --x)
    {
        f[p[x]] = a[x];
        if (son[x])
            update(x, ans[son[x]] + 1);
        for (int y : v[x])
            if (y != son[x])
            {
                for (int j = 0; j < h[y]; ++j)
                {
                    f[p[x] + j + 1] += f[p[y] + j];
                    update(x, j + 1);
                }
            }
    }
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
