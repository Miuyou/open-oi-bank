#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 60;
struct Mat
{
    long long a[3][3];
} tr[4 * N];
int w[N], c;
Mat mul(Mat x, Mat y)
{
    Mat z;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            z.a[i][j] = -inf;
            for (int k = 0; k < 3; ++k)
            {
                if (x.a[i][k] == -inf || y.a[k][j] == -inf)
                    continue;
                z.a[i][j] = max(z.a[i][j], x.a[i][k] + y.a[k][j]);
            }
        }
    }
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        tr[p] = {{{0, -w[l], -inf}, {-inf, 0, w[l] - c}, {0, -inf, -inf}}};
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    tr[p] = mul(tr[p * 2], tr[p * 2 + 1]);
}
void change(int p, int l, int r, int x)
{
    if (l == r)
    {
        build(p, l, r);
        return;
    }
    int m = (l + r) / 2;
    if (x <= m)
        change(p * 2, l, m, x);
    else
        change(p * 2 + 1, m + 1, r, x);
    tr[p] = mul(tr[p * 2], tr[p * 2 + 1]);
}
Mat ask(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
        return tr[p];
    int m = (l + r) / 2;
    if (y <= m)
        return ask(p * 2, l, m, x, y);
    if (x > m)
        return ask(p * 2 + 1, m + 1, r, x, y);
    return mul(ask(p * 2, l, m, x, y), ask(p * 2 + 1, m + 1, r, x, y));
}
int main()
{
    int n, q;
    cin >> n >> q >> c;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    build(1, 1, n);
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
        {
            w[x] = y;
            change(1, 1, n, x);
        }
        else
        {
            Mat t = ask(1, 1, n, x, y);
            cout << max(t.a[0][0], t.a[0][2]) << '\n';
        }
    }
}
