#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
const long long inf = 1LL << 60;
struct Mat
{
    long long a[3][3];
} tr[4 * N];
char s[N];
int w[N];
Mat mul(Mat x, Mat y)
{
    Mat z;
    for (int i = 0; i < 3; ++i)
    {
        for (int j = 0; j < 3; ++j)
        {
            z.a[i][j] = inf;
            for (int k = 0; k < 3; ++k)
                z.a[i][j] = min(z.a[i][j], x.a[i][k] + y.a[k][j]);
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
                tr[p].a[i][j] = inf;
            tr[p].a[i][i] = w[l];
            int j = i + (s[l] == 'A' + i);
            if (j < 3)
                tr[p].a[i][j] = 0;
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
    cin >> n >> q >> (s + 1);
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    build(1, 1, n);
    while (q--)
    {
        int p;
        cin >> p >> s[p] >> w[p];
        change(1, 1, n, p);
        cout << *min_element(tr[1].a[0], tr[1].a[0] + 3) << '\n';
    }
}
