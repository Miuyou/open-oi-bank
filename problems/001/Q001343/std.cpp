#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int fa[N * 2], sz[N * 2], pos[N * 2], group[N], id[N], tot;

int find(int x)
{
    return fa[x] == x ? x : fa[x] = find(fa[x]);
}
int join(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return x;
}
void place(int i, int y)
{
    int x = id[i] = ++tot;
    fa[x] = x;
    sz[x] = 1;
    group[y] = join(group[y], x);
    pos[group[y]] = y;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 1; i <= m; ++i)
    {
        int y;
        cin >> y;
        place(i, y);
    }
    while (q--)
    {
        char c;
        int x, y;
        cin >> c >> x;
        if (c == 'Q')
        {
            cout << pos[find(id[x])] << '\n';
            continue;
        }
        cin >> y;
        if (c == 'P')
            place(x, y);
        else if (x != y && group[x])
        {
            group[y] = join(group[x], group[y]);
            group[x] = 0;
            pos[group[y]] = y;
        }
    }
}
