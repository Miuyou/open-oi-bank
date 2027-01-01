#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], w[N], f[N];
long long g[N], d[N];
vector<int> v[N];
int main()
{
    int n;
    long long k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        if (p)
            v[p].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int x = n; x >= 1; --x)
    {
        int m = 0;
        if (a[x])
            d[++m] = 0;
        for (int y : v[x])
        {
            f[x] += f[y];
            if (g[y] >= 0)
                d[++m] = g[y] + w[y];
        }
        sort(d + 1, d + m + 1);
        while (m >= 2 && d[m] + d[m - 1] > k)
        {
            --m;
            ++f[x];
        }
        g[x] = m ? d[m] : -1;
    }
    cout << f[1];
}
