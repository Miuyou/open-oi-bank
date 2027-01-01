#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
struct node
{
    int c[3], p[3], f[3];
} t[4 * N];
int tag[4 * N];
string s;
void pull(int p, int w)
{
    node &a = t[p * 2], &b = t[p * 2 + 1];
    for (int i = 0; i < 3; ++i)
    {
        int j = (i + 1) % 3, k = (i + 2) % 3;
        t[p].c[i] = a.c[i] + b.c[i];
        t[p].p[i] = (a.p[i] + b.p[i] + 1LL * a.c[i] * b.c[j]) % mod;
        long long z = (1LL * a.p[i] * b.c[k] + 1LL * a.c[i] * b.p[j]) % mod;
        t[p].f[i] = (a.f[i] + b.f[i] + z * w) % mod;
    }
}
void build(int p, int l, int r)
{
    if (l == r)
    {
        t[p].c[s[l - 1] - 'A'] = 1;
        return;
    }
    int mid = (l + r) / 2;
    build(p * 2, l, mid);
    build(p * 2 + 1, mid + 1, r);
    pull(p, r - l + 1);
}
void turn(int p, int x)
{
    node a = t[p];
    for (int i = 0; i < 3; ++i)
    {
        int j = (i + x) % 3;
        t[p].c[j] = a.c[i];
        t[p].p[j] = a.p[i];
        t[p].f[j] = a.f[i];
    }
    tag[p] = (tag[p] + x) % 3;
}
void update(int p, int l, int r, int x, int y)
{
    if (x <= l && r <= y)
    {
        turn(p, 1);
        return;
    }
    if (tag[p])
    {
        turn(p * 2, tag[p]);
        turn(p * 2 + 1, tag[p]);
        tag[p] = 0;
    }
    int mid = (l + r) / 2;
    if (x <= mid)
        update(p * 2, l, mid, x, y);
    if (y > mid)
        update(p * 2 + 1, mid + 1, r, x, y);
    pull(p, r - l + 1);
}
int main()
{
    int n, q;
    cin >> n >> q >> s;
    build(1, 1, n);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        update(1, 1, n, x, y);
        cout << t[1].f[0] << "\n";
    }
}
