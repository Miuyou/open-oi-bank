#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
long long s[N], k[N], b[N];
void build(int p, int l, int r)
{
    if (l == r)
    {
        cin >> s[p];
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    s[p] = s[p * 2] + s[p * 2 + 1];
}
void put(int p, int l, int r, long long x, long long y)
{
    k[p] += x;
    b[p] += y;
    s[p] += (x * (l + r) + 2 * y) * (r - l + 1) / 2;
}
int L, R, op;
long long x, y;
long long work(int p, int l, int r)
{
    if (L <= l && r <= R)
    {
        if (op == 1)
            put(p, l, r, x, y);
        return s[p];
    }
    int m = (l + r) / 2;
    if (k[p] || b[p])
    {
        put(p * 2, l, m, k[p], b[p]);
        put(p * 2 + 1, m + 1, r, k[p], b[p]);
        k[p] = b[p] = 0;
    }
    long long z = 0;
    if (L <= m)
        z += work(p * 2, l, m);
    if (R > m)
        z += work(p * 2 + 1, m + 1, r);
    s[p] = s[p * 2] + s[p * 2 + 1];
    return z;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        cin >> op >> L >> R;
        if (op == 1)
        {
            cin >> y >> x;
            y -= x * L;
        }
        long long z = work(1, 1, n);
        if (op == 2)
            cout << z << '\n';
    }
}
