#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int st[19][N * 2], d[N], p[N], tot, lg[N * 2];
void dfs(int x, int fa)
{
    p[x] = ++tot;
    st[0][tot] = x;
    for (int y : v[x])
        if (y != fa)
        {
            d[y] = d[x] + 1;
            dfs(y, x);
            st[0][++tot] = x;
        }
}
int low(int x, int y)
{
    return d[x] < d[y] ? x : y;
}
int lca(int x, int y)
{
    int l = p[x], r = p[y];
    if (l > r)
        swap(l, r);
    int k = lg[r - l + 1];
    return low(st[k][l], st[k][r - (1 << k) + 1]);
}
int main()
{
    int q;
    cin >> n >> q;
    read();
    dfs(1, 0);
    for (int i = 2; i <= tot; ++i)
        lg[i] = lg[i / 2] + 1;
    for (int k = 1; k <= lg[tot]; ++k)
        for (int i = 1; i + (1 << k) - 1 <= tot; ++i)
            st[k][i] = low(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
    while (q--)
    {
        int x, y, z;
        cin >> x >> y >> z;
        int a = lca(x, y), b = lca(y, z), c = lca(z, x);
        if (d[b] > d[a])
            a = b;
        if (d[c] > d[a])
            a = c;
        cout << a << "\n";
    }
}
