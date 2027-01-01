#include <bits/stdc++.h>
using namespace std;
const int N = 155;
const int M = 2005;
const int mod = 1000000007;
struct node
{
    int h, w, a, id;
    bool operator<(const node &p) const
    {
        if (h != p.h)
            return h < p.h;
        return id < p.id;
    }
} p[N];
int f[21][M], g[N][21][M], s[M];
int main()
{
    int n, k, b;
    cin >> n >> k >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i].h >> p[i].w >> p[i].a;
        p[i].id = i;
    }
    sort(p + 1, p + n + 1);
    g[n + 1][0][0] = 1;
    for (int i = n; i >= 1; --i)
    {
        int w = p[i].w;
        for (int j = 0; j <= k; ++j)
        {
            for (int c = 0; c <= b; ++c)
            {
                int x = g[i + 1][j][c];
                if (j && c >= w)
                    x = (x + g[i + 1][j - 1][c - w]) % mod;
                g[i][j][c] = x;
            }
        }
    }
    int ans = 0;
    f[0][0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int w = p[i].w;
        if (p[i].a && w <= b)
        {
            s[0] = g[i + 1][k][0];
            for (int c = 1; c <= b - w; ++c)
                s[c] = (s[c - 1] + g[i + 1][k][c]) % mod;
            for (int c = 0; c <= b - w; ++c)
                ans = (ans + 1LL * f[k][c] * s[b - w - c]) % mod;
        }
        for (int j = k; j >= 1; --j)
        {
            for (int c = w; c <= b; ++c)
                f[j][c] = (f[j][c] + f[j - 1][c - w]) % mod;
        }
    }
    cout << ans;
}
