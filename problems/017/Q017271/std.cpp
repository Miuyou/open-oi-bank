#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
int a[N], b[N], c[N], w[N], id[N];
long long f[N], g[N];
bool cmp(int x, int y)
{
    return a[x] < a[y];
}
bool low(int x, int y)
{
    return a[x] < a[y] && b[x] < b[y] && c[x] < c[y];
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> b[i] >> c[i] >> w[i];
        id[i] = i;
        f[i] = g[i] = w[i];
    }
    sort(id + 1, id + n + 1, cmp);
    for (int i = 1; i <= n; ++i)
    {
        int x = id[i];
        for (int j = 1; j < i; ++j)
        {
            int y = id[j];
            if (low(y, x))
                f[x] = max(f[x], f[y] + w[x]);
        }
    }
    for (int i = n; i >= 1; --i)
    {
        int x = id[i];
        for (int j = i + 1; j <= n; ++j)
        {
            int y = id[j];
            if (low(x, y))
                g[x] = max(g[x], g[y] + w[x]);
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] + g[i] - w[i] << " ";
}
