#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, p[N], d[N], q[N], r;
void build()
{
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    for (int i = 1; i <= r; ++i)
    {
        int x = p[q[i]];
        if (!--d[x])
            q[++r] = x;
    }
}

int f[18][N], id[N], pos[N], len[N], dep[N];
int jump(int x, int k)
{
    for (int i = 0; i < 18; ++i)
        if (k >> i & 1)
            x = f[i][x];
    return x;
}
int main()
{
    int m;
    cin >> n >> m;
    build();
    for (int i = 1; i <= n; ++i)
        if (d[i] && !id[i])
        {
            for (int x = i; !id[x]; x = p[x])
            {
                id[x] = i;
                pos[x] = len[i]++;
            }
        }
    for (int i = r; i; --i)
    {
        int x = q[i];
        id[x] = id[p[x]];
        dep[x] = dep[p[x]] + 1;
    }
    for (int i = 1; i <= n; ++i)
        f[0][i] = p[i];
    for (int i = 1; i < 18; ++i)
        for (int j = 1; j <= n; ++j)
            f[i][j] = f[i - 1][f[i - 1][j]];
    while (m--)
    {
        int x, y;
        cin >> x >> y;
        if (id[x] != id[y] || dep[x] < dep[y])
        {
            puts("-1");
            continue;
        }
        int k = dep[x] - dep[y];
        x = jump(x, k);
        if (dep[y])
            cout << (x == y ? k : -1) << "\n";
        else
        {
            int l = len[id[x]];
            cout << k + (pos[y] - pos[x] + l) % l << "\n";
        }
    }
}
