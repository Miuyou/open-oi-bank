#include <bits/stdc++.h>
using namespace std;
int n, m, dx[] = {-1, 0, 1, 0}, dy[] = {0, 1, 0, -1};
string a[45];
struct car
{
    int x, y, d;
    int id() const
    {
        return (x * m + y) * 4 + d;
    }
};
bool same(car x, car y)
{
    return x.x == y.x && x.y == y.y;
}
car go(car p, int turn)
{
    int x = p.x + dx[p.d], y = p.y + dy[p.d];
    if (x < 0 || x >= n || y < 0 || y >= m || a[x][y] == '#')
        p.d = (p.d + turn) % 4;
    else
        p = {x, y, p.d};
    return p;
}
int main()
{
    cin >> n >> m;
    car u{}, v{};
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            if (a[i][j] == 'A')
                u = {i, j, 0};
            if (a[i][j] == 'B')
                v = {i, j, 0};
        }
    }
    cin >> u.d >> v.d;
    int k = 4 * n * m;
    vector<bool> seen(k * k);
    for (int t = 0;; t += 2)
    {
        int id = u.id() * k + v.id();
        if (seen[id])
            break;
        seen[id] = true;
        car p = go(u, 1), q = go(v, 3);
        if (same(u, q) && same(v, p))
        {
            cout << t + 1;
            return 0;
        }
        if (same(p, q))
        {
            cout << t + 2;
            return 0;
        }
        u = p;
        v = q;
    }
    cout << -1;
}
