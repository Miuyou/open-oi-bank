#include <bits/stdc++.h>
using namespace std;
const int N = 410, M = N * N, mod = 1000000007;
int fa[M], sz[M], c[M][2], p[N];
string a[N];
int id(int i, int j)
{
    if (i > j)
        swap(i, j);
    return i * N + j;
}
int find(int x)
{
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}
void join(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
        {
            int t = id(i, j);
            fa[t] = t;
            sz[t] = 1;
        }
    while (m--)
    {
        for (int i = 0; i < n; ++i)
        {
            cin >> p[i];
            --p[i];
        }
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                join(id(i, j), id(p[i], p[j]));
    }
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            ++c[find(id(i, j))][a[i][j] - '0'];
    int ans = 0, ways = 1;
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
        {
            int t = id(i, j);
            if (find(t) != t)
                continue;
            ans += min(c[t][0], c[t][1]);
            if (c[t][0] == c[t][1])
                ways = ways * 2 % mod;
        }
    cout << ans << " " << ways << "\n";
}
