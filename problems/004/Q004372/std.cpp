#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const int mod = 1000000007;
struct Mat
{
    int a[3][3];
} tr[4 * N];
char s[N];
Mat mul(Mat x, Mat y)
{
    Mat z = {};
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            long long t = 0;
            for (int k = 0; k < 3; ++k)
                t += 1LL * x.a[i][k] * y.a[k][j];
            z.a[i][j] = t % mod;
        }
    }
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        Mat t = {};
        for (int i = 0; i < 3; ++i)
            t.a[i][i] = t.a[i][s[l] - 'A'] = 1;
        tr[p] = t;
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
    cin >> n >> q >> (s + 1);
    build(1, 1, n);
    while (q--)
    {
        int op, x;
        cin >> op >> x;
        if (op == 1)
        {
            cin >> s[x];
            change(1, 1, n, x);
        }
        else
        {
            int y;
            cin >> y;
            Mat t = ask(1, 1, n, x, y);
            cout << (t.a[2][0] + t.a[2][1]) % mod << '\n';
        }
    }
}
