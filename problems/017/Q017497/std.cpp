#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
struct node
{
    long long f[3][3];
} tr[N * 4];
node day(int a, int b)
{
    node s;
    int w[3] = {0, a, b};
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            s.f[i][j] = i == j && i ? -inf : w[j];
    return s;
}
void pull(int u)
{
    node &a = tr[u * 2], &b = tr[u * 2 + 1], &c = tr[u];
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            c.f[i][j] = -inf;
            for (int k = 0; k < 3; ++k)
            {
                if (a.f[i][k] == -inf || b.f[k][j] == -inf)
                    continue;
                c.f[i][j] = max(c.f[i][j], a.f[i][k] + b.f[k][j]);
            }
        }
    }
}
void build(int u, int l, int r)
{
    if (l == r)
    {
        int a, b;
        cin >> a >> b;
        tr[u] = day(a, b);
        return;
    }
    int m = (l + r) / 2;
    build(u * 2, l, m);
    build(u * 2 + 1, m + 1, r);
    pull(u);
}
void change(int u, int l, int r, int i, int x, int y)
{
    if (l == r)
    {
        tr[u] = day(x, y);
        return;
    }
    int m = (l + r) / 2;
    if (i <= m)
        change(u * 2, l, m, i, x, y);
    else
        change(u * 2 + 1, m + 1, r, i, x, y);
    pull(u);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int i, x, y;
        cin >> i >> x >> y;
        change(1, 1, n, i, x, y);
        cout << *max_element(tr[1].f[0], tr[1].f[0] + 3) << "\n";
    }
}
