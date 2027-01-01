#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
long long s[N][7];
int tag[N];
void up(int p)
{
    for (int i = 0; i <= 6; ++i)
        s[p][i] = s[p * 2][i] + s[p * 2 + 1][i];
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> s[p][0];
        for (int i = 1; i <= 6; ++i)
            s[p][i] = sqrtl(s[p][i - 1]);
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    up(p);
}
void put(int p, int k)
{
    for (int i = 0; i < 6; ++i)
        s[p][i] = s[p][min(6, i + k)];
    tag[p] = min(6, tag[p] + k);
}
long long work(int p, int l, int r, int x, int y, int k)
{
    if (x <= l && r <= y)
    {
        if (k)
            put(p, k);
        return s[p][0];
    }
    if (tag[p])
    {
        put(p * 2, tag[p]);
        put(p * 2 + 1, tag[p]);
        tag[p] = 0;
    }
    int m = (l + r) / 2;
    long long z = 0;
    if (x <= m)
        z += work(p * 2, l, m, x, y, k);
    if (y > m)
        z += work(p * 2 + 1, m + 1, r, x, y, k);
    up(p);
    return z;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int t, l, r, k;
        cin >> t >> l >> r;
        if (t == 1)
        {
            cin >> k;
            work(1, 1, n, l, r, k);
        }
        else
            cout << work(1, 1, n, l, r, 0) << '\n';
    }
}
