#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
int a[N], g[N], p[N];
long long f[N];
int main()
{
    int n, m, d;
    cin >> n >> m >> d;
    for (int i = 1; i <= m; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= i && j <= m; ++j)
        {
            int t = i - j - d;
            if (i == j)
                t = 0;
            else if (t <= 0 || !g[t])
                continue;
            long long x = f[t] + a[j];
            int k = g[t] + 1;
            if (!g[i] || x > f[i] || (x == f[i] && k < g[i]))
            {
                f[i] = x;
                g[i] = k;
                p[i] = j;
            }
        }
    }
    if (!g[n])
    {
        cout << "NO";
        return 0;
    }
    cout << f[n] << " " << g[n] << "\n";
    while (n)
    {
        cout << p[n];
        if (n == p[n])
            break;
        cout << " ";
        n -= p[n] + d;
    }
}
