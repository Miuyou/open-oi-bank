#include <bits/stdc++.h>
using namespace std;
const long long neg = -4000000000000000000LL;
struct Mat
{
    long long a[2][2];
};
Mat mul(Mat x, Mat y)
{
    Mat z;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
        {
            z.a[i][j] = neg;
            for (int k = 0; k < 2; ++k)
                z.a[i][j] = max(z.a[i][j], x.a[i][k] + y.a[k][j]);
        }
    return z;
}
const int N = 100005;
int n, q;
long long a[N];
Mat tr[N * 4];
Mat make(long long w)
{
    Mat z = {{{0, 0}, {w, neg}}};
    return z;
}
void build(int x, int l, int r)
{
    if (l == r)
    {
        tr[x] = make(a[l]);
        return;
    }
    int mid = (l + r) / 2;
    build(x * 2, l, mid);
    build(x * 2 + 1, mid + 1, r);
    tr[x] = mul(tr[x * 2 + 1], tr[x * 2]);
}
void update(int x, int l, int r, int p, long long w)
{
    if (l == r)
    {
        tr[x] = make(w);
        return;
    }
    int mid = (l + r) / 2;
    if (p <= mid)
        update(x * 2, l, mid, p, w);
    else
        update(x * 2 + 1, mid + 1, r, p, w);
    tr[x] = mul(tr[x * 2 + 1], tr[x * 2]);
}
int main()
{
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    build(1, 1, n);
    while (q--)
    {
        int u;
        long long w;
        cin >> u >> w;
        update(1, 1, n, u, w);
        cout << max(tr[1].a[0][0], tr[1].a[1][0]) << '\n';
    }
}
