#include <bits/stdc++.h>
using namespace std;
const int N = 35, mod = 1000000007, inf = 1000000000;
struct Step
{
    int to, out;
};
Step a[N][2], b[N][2];
struct Val
{
    int len, cnt;
};
Val f[2][N][N];
void update(Val &x, int len, int cnt)
{
    if (len < x.len)
        x = {len, cnt};
    else if (len == x.len)
        x.cnt = (x.cnt + cnt) % mod;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int d = 0; d < 2; ++d)
            cin >> a[i][d].to >> a[i][d].out;
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int d = 0; d < 2; ++d)
            cin >> b[i][d].to >> b[i][d].out;
    }
    string s;
    cin >> s;
    int u = 1, v = 1, j = 0;
    while (j < m)
    {
        int d = s[j] - '0';
        if (a[u][d].out != b[v][d].out)
            break;
        u = a[u][d].to;
        v = b[v][d].to;
        ++j;
    }
    if (j == m)
    {
        cout << 0;
        return 0;
    }
    for (int x = 1; x <= n; ++x)
    {
        for (int y = 1; y <= n; ++y)
            f[0][x][y] = {inf, 0};
    }
    f[0][1][1] = {0, 1};
    Val ans = {inf, 0};
    for (int i = 0; i <= j; ++i)
    {
        int p = i % 2, q = p ^ 1, d = s[i] - '0';
        for (int x = 1; x <= n; ++x)
        {
            for (int y = 1; y <= n; ++y)
                f[q][x][y] = {inf, 0};
        }
        for (int x = 1; x <= n; ++x)
        {
            for (int y = 1; y <= n; ++y)
            {
                Val z = f[p][x][y];
                if (z.len == inf)
                    continue;
                Step h = a[x][d], k = b[y][d];
                if (i == j)
                {
                    if (h.out != k.out)
                        update(ans, z.len + 1, z.cnt);
                    continue;
                }
                update(f[q][x][y], z.len, z.cnt);
                if (h.out == k.out)
                    update(f[q][h.to][k.to], z.len + 1, z.cnt);
            }
        }
    }
    cout << j + 1 << " " << ans.len << " " << ans.cnt;
}
