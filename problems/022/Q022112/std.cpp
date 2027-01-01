#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int main()
{
    int n, m;
    cin >> n >> m;
    vector<int> a(n * m);
    for (int &x : a)
        cin >> x;
    int w = m + 1;
    vector<array<int, 2>> c(n * w);
    vector<array<long long, 2>> f(w), g(w);
    for (int i = n - 1; i >= 0; --i)
    {
        for (int y = 0; y <= m; ++y)
        {
            auto &b = c[i * w + y];
            g[y] = {inf, inf};
            for (int j = 1; j <= m; ++j)
            {
                if (j == y)
                    continue;
                int k = i + 1 < n && c[(i + 1) * w + j][0] == y;
                long long t = a[i * m + j - 1] + f[j][k];
                if (t < g[y][0])
                {
                    g[y][1] = g[y][0];
                    b[1] = b[0];
                    g[y][0] = t;
                    b[0] = j;
                }
                else if (t < g[y][1])
                {
                    g[y][1] = t;
                    b[1] = j;
                }
            }
        }
        f.swap(g);
    }
    cout << f[0][0] << "\n";
    int x = 0, y = 0;
    for (int i = 0; i < n; ++i)
    {
        auto b = c[i * w + y];
        int j = b[b[0] == x];
        cout << j << (i + 1 == n ? '\n' : ' ');
        x = y;
        y = j;
    }
}
