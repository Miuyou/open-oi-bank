#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
int phi[N];
ll f[N][2], g[N][2];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i][1];
        phi[i] = i;
    }
    for (int i = 2; i <= n; ++i)
    {
        if (phi[i] != i)
            continue;
        for (int j = i; j <= n; j += i)
            phi[j] -= phi[j] / i;
    }
    for (int y = n; y > 1; --y)
    {
        int x = phi[y];
        f[x][0] += max(f[y][0], f[y][1]);
        f[x][1] += f[y][0];
    }
    g[1][0] = f[1][0];
    g[1][1] = f[1][1];
    for (int y = 2; y <= n; ++y)
    {
        int x = phi[y];
        ll a = g[x][0] - max(f[y][0], f[y][1]);
        ll b = g[x][1] - f[y][0];
        g[y][0] = f[y][0] + max(a, b);
        g[y][1] = f[y][1] + a;
    }
    while (q--)
    {
        int x, b;
        cin >> x >> b;
        cout << g[x][b] << "\n";
    }
}
