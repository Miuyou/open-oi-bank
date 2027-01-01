#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[18][N], dep[N];
long long s[N];

int lca(int x, int y)
{
    if (dep[x] < dep[y])
        swap(x, y);
    int d = dep[x] - dep[y];
    for (int j = 0; d; ++j, d >>= 1)
        if (d & 1)
            x = f[j][x];
    if (x == y)
        return x;
    for (int j = 17; j >= 0; --j)
    {
        if (f[j][x] == f[j][y])
            continue;
        x = f[j][x];
        y = f[j][y];
    }
    return f[0][x];
}

int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int c, w, d, p = 0;
        cin >> c >> w >> d;
        for (int j = 0; j < d; ++j)
        {
            int x;
            cin >> x;
            int u = 1 + (ans + x) % (i - 1);
            if (j == 0)
                p = u;
            else
                p = lca(p, u);
        }
        dep[i] = dep[p] + 1;
        f[0][i] = p;
        for (int j = 1; j < 18; ++j)
            f[j][i] = f[j - 1][f[j - 1][i]];
        s[i] = s[p] + c;
        ans += s[i] * w;
        cout << ans << "\n";
    }
}
