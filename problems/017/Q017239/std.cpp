#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], b[N];
long long f[N], g[N];
vector<int> v[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> b[i];
    for (int x = n; x >= 1; --x)
    {
        if (v[x].empty())
        {
            f[x] = g[x] = a[x];
            continue;
        }
        f[x] = -(1LL << 60);
        g[x] = 1LL << 60;
        for (int y : v[x])
        {
            if (b[y] == 1)
            {
                f[x] = max(f[x], a[x] + f[y]);
                g[x] = min(g[x], a[x] + g[y]);
            }
            else
            {
                f[x] = max(f[x], a[x] - g[y]);
                g[x] = min(g[x], a[x] - f[y]);
            }
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << f[i] << " ";
}
