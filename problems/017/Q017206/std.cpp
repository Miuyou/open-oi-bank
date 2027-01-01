#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
long long f[N][3], g[N][3];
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
    long long ans = 0;
    for (int x = n; x >= 1; --x)
    {
        if (a[x])
            f[x][a[x]] = 1;
        for (int y : v[x])
        {
            for (int c = 1; c <= 2; ++c)
            {
                g[y][c] += f[y][c];
                ans += f[x][3 - c] * g[y][c] + g[x][3 - c] * f[y][c];
            }
            if (!a[x])
            {
                for (int c = 1; c <= 2; ++c)
                {
                    f[x][c] += f[y][c];
                    g[x][c] += g[y][c];
                }
            }
        }
    }
    cout << ans;
}
