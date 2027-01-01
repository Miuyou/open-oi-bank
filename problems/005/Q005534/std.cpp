#include <bits/stdc++.h>
using namespace std;
const int N = 4010;
int n, m;

vector<int> v[N];
void read()
{
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int c[N], a[3];
bool dfs(int x, int k)
{
    c[x] = k;
    ++a[k];
    for (int y : v[x])
    {
        if (c[y] == k)
            return 0;
        if (!c[y] && !dfs(y, 3 - k))
            return 0;
    }
    return 1;
}

const int mod = 998244353;
int f[N], g[N], b[N];
int main()
{
    int l, k, r;
    cin >> n >> m >> l >> k >> r;
    read();
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
        if (!c[i])
        {
            a[1] = a[2] = 0;
            if (!dfs(i, 1))
            {
                puts("0");
                return 0;
            }
            for (int j = 0; j <= k; ++j)
            {
                g[j] = 0;
                for (int t = 1; t <= 2; ++t)
                    if (j >= a[t])
                        g[j] = (g[j] + f[j - a[t]]) % mod;
            }
            copy(g, g + k + 1, f);
        }
    b[0] = 1;
    for (int i = 1; i <= l + r; ++i)
        for (int j = min(i, l); j; --j)
            b[j] = (b[j] + b[j - 1]) % mod;
    cout << 1LL * f[k] * b[l] % mod;
}
