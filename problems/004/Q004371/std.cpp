#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
const int mod = 1000000007;
struct Mat
{
    int a[2][2];
} tr[4 * N];
char s[N];
Mat mul(Mat x, Mat y)
{
    Mat z = {};
    for (int i = 0; i < 2; ++i)
    {
        for (int j = 0; j < 2; ++j)
        {
            for (int k = 0; k < 2; ++k)
            {
                z.a[i][j] = (z.a[i][j] + 1LL * x.a[i][k] * y.a[k][j]) % mod;
            }
        }
    }
    return z;
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        int b = s[l] == '.';
        tr[p] = {{{b, 1}, {b, 0}}};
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
        s[x] = s[x] == '.' ? '#' : '.';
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
int main()
{
    int n, q;
    cin >> n >> q >> (s + 1);
    build(1, 1, n);
    while (q--)
    {
        int x;
        cin >> x;
        change(1, 1, n, x);
        cout << tr[1].a[0][0] << '\n';
    }
}
