#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10, K = 40 + 1;
struct Score
{
    long long val;
    int cnt;
} f[N][K], g[K];
int len[N], k;

void update(int x, int y, int v)
{
    int i = 1, j = 1, z = 0;
    while (z < k && (i <= len[x] || j <= len[y]))
    {
        if (j > len[y] || (i <= len[x] && f[x][i].val > f[y][j].val + v))
        {
            g[++z] = f[x][i++];
        }
        else if (i > len[x] || f[x][i].val < f[y][j].val + v)
        {
            g[++z] = f[y][j++];
            g[z].val += v;
        }
        else
        {
            g[++z] = {f[x][i].val, min(k, f[x][i].cnt + f[y][j].cnt)};
            ++i;
            ++j;
        }
    }
    len[x] = z;
    copy(g + 1, g + z + 1, f[x] + 1);
}

int main()
{
    int n, c;
    cin >> n >> c >> k;
    f[0][1] = {0, 1};
    len[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int t, v;
        cin >> t >> v;
        for (int x = c; x >= t; --x)
            update(x, x - t, v);
    }
    int p = 1, r = k;
    while (p <= len[c] && r > f[c][p].cnt)
    {
        r -= f[c][p].cnt;
        ++p;
    }
    if (p <= len[c])
        cout << f[c][p].val;
    else
        cout << "NONE";
    cout << " ";
    if (k <= len[c])
        cout << f[c][k].val;
    else
        cout << "NONE";
    cout << "\n";
    return 0;
}
