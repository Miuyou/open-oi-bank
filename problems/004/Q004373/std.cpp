#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const int mod = 1000000007;
struct Mat
{
    int a[3][3];
} tr[4 * N];
int a[N];
Mat mul(Mat x, Mat y)
{
    Mat z;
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
        for (int i = 0; i < 3; ++i)
        {
            for (int j = 0; j < 3; ++j)
                tr[p].a[i][j] = (a[l] >> j & 1) && i != j;
        }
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
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, 1, n);
    while (q--)
    {
        int p, x;
        cin >> p >> x;
        a[p] = x;
        change(1, 1, n, p);
        int ans = 0;
        for (int i = 0; i < 3; ++i)
            ans = (ans + tr[1].a[i][i]) % mod;
        cout << ans << '\n';
    }
}
