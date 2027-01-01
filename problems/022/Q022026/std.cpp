#include <bits/stdc++.h>
using namespace std;
const int N = 610;
struct Cell
{
    int x, y;
};
int n, m, q, total, cnt[N][N], both[N][N][4];
char a[N][N];
long long ans;
int &joint(Cell u, Cell v)
{
    int k = u.x == v.x ? 0 : 2 + v.y - u.y;
    return both[u.x][u.y][k];
}
void change(Cell u, Cell v, Cell w, int d)
{
    int &x = cnt[u.x][u.y], &y = cnt[v.x][v.y], &z = cnt[w.x][w.y];
    int &p = joint(u, v), &b = joint(u, w), &c = joint(v, w);
    if (d == 1)
        ans += total - x - y - z + p + b + c;
    total += d;
    x += d;
    y += d;
    z += d;
    p += d;
    b += d;
    c += d;
    if (d == -1)
        ans -= total - x - y - z + p + b + c;
}
void box(int i, int j, int d)
{
    if (i < 1 || i >= n || j < 1 || j >= m)
        return;
    Cell s[4];
    int k = 0;
    for (int x = i; x <= i + 1; ++x)
    {
        for (int y = j; y <= j + 1; ++y)
        {
            if (a[x][y] == '.')
                s[k++] = {x, y};
        }
    }
    for (int x = 0; x < k; ++x)
    {
        for (int y = x + 1; y < k; ++y)
        {
            for (int z = y + 1; z < k; ++z)
                change(s[x], s[y], s[z], d);
        }
    }
}
void around(int x, int y, int d)
{
    for (int i = x - 1; i <= x; ++i)
    {
        for (int j = y - 1; j <= y; ++j)
            box(i, j, d);
    }
}
int main()
{
    cin >> n >> m >> q;
    for (int i = 1; i <= n; ++i)
        cin >> (a[i] + 1);
    for (int i = 1; i < n; ++i)
    {
        for (int j = 1; j < m; ++j)
            box(i, j, 1);
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        around(x, y, -1);
        a[x][y] = a[x][y] == '.' ? '#' : '.';
        around(x, y, 1);
        cout << ans << "\n";
    }
}
