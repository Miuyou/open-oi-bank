#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 16;
const long long inf = 1LL << 60;
long long f[N];
int g[N];
char s[20];
int main()
{
    int n, m;
    cin >> n >> m;
    int all = (1 << m) - 1;
    fill(f + 1, f + all + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        int c, a = 0;
        cin >> c >> s;
        for (int j = 0; j < m; ++j)
            if (s[j] == '1')
                a |= 1 << j;
        for (int x = all; x >= 0; --x)
        {
            if (f[x] == inf)
                continue;
            int y = x | a;
            long long w = f[x] + c;
            if (w < f[y] || (w == f[y] && g[x] + 1 < g[y]))
            {
                f[y] = w;
                g[y] = g[x] + 1;
            }
        }
    }
    if (f[all] == inf)
        cout << -1;
    else
        cout << f[all] << " " << g[all];
}
