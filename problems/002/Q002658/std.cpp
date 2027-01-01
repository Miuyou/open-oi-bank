#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int p[N], sz[N];
map<int, int> bad[N];
int find(int x)
{
    return p[x] == x ? x : p[x] = find(p[x]);
}
int join(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return sz[x];
    auto it = bad[x].find(y);
    if (it != bad[x].end())
        return -it->second;
    if (sz[x] < sz[y])
        swap(x, y);
    for (auto [z, c] : bad[y])
    {
        bad[z].erase(y);
        bad[z][x] += c;
        bad[x][z] += c;
    }
    bad[y].clear();
    p[y] = x;
    sz[x] += sz[y];
    return sz[x];
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        p[i] = i, sz[i] = 1;
    while (m--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        bad[x][y]++;
        bad[y][x]++;
    }
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        printf("%d\n", join(x, y));
    }
}
