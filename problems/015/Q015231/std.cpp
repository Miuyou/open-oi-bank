#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
using Table = array<int, 3>;
const Table identitymap = {0, 1, 2};
struct Info
{
    int c[3];
    long long p[3][3];
};
Info a[N * 4];
Table tag[N * 4];
Info join(const Info &x, const Info &y)
{
    Info z = {};
    for (int i = 0; i < 3; ++i)
    {
        z.c[i] = x.c[i] + y.c[i];
        for (int j = 0; j < 3; ++j)
            z.p[i][j] = x.p[i][j] + y.p[i][j] + 1LL * x.c[i] * y.c[j];
    }
    return z;
}
void applytag(int p, Table f)
{
    Info z = {};
    for (int i = 0; i < 3; ++i)
    {
        z.c[f[i]] += a[p].c[i];
        for (int j = 0; j < 3; ++j)
            z.p[f[i]][f[j]] += a[p].p[i][j];
        tag[p][i] = f[tag[p][i]];
    }
    a[p] = z;
}
void push(int p)
{
    if (tag[p] == identitymap)
        return;
    applytag(p * 2, tag[p]);
    applytag(p * 2 + 1, tag[p]);
    tag[p] = identitymap;
}
void build(int p, int l, int r)
{
    tag[p] = identitymap;
    if (l == r)
    {
        int x;
        cin >> x;
        ++a[p].c[x];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    a[p] = join(a[p * 2], a[p * 2 + 1]);
}
void change(int p, int l, int r, int x, int y, Table f)
{
    if (x <= l && r <= y)
    {
        applytag(p, f);
        return;
    }
    push(p);
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x, y, f);
    if (y > m)
        change(p * 2 + 1, m + 1, r, x, y, f);
    a[p] = join(a[p * 2], a[p * 2 + 1]);
}
Info query(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return a[p];
    push(p);
    int m = (l + r) / 2;
    if (y <= m)
        return query(p * 2, l, m, x, y);
    if (x > m)
        return query(p * 2 + 1, m + 1, r, x, y);
    return join(query(p * 2, l, m, x, y), query(p * 2 + 1, m + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            Table f;
            for (int &x : f)
                cin >> x;
            change(1, 1, n, l, r, f);
        }
        else
        {
            Info s = query(1, 1, n, l, r);
            cout << s.p[0][1] + s.p[1][2] + s.p[2][0] << "\n";
        }
    }
}
