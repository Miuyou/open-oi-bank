#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
struct segment
{
    int l, r;
    long long a, b, d;
    long long num(int x)
    {
        return a * x + b;
    }
} s[N];
int t[N * 4];
bool better(int i, int j, int x)
{
    if (!i || !j)
        return i > j;
    __int128 u = (__int128)s[i].num(x) * s[j].d;
    __int128 v = (__int128)s[j].num(x) * s[i].d;
    return u != v ? u > v : i < j;
}
void insert(int p, int l, int r, int i)
{
    if (!t[p])
    {
        t[p] = i;
        return;
    }
    int mid = (l + r) / 2;
    if (better(i, t[p], mid))
        swap(i, t[p]);
    if (l == r)
        return;
    if (better(i, t[p], l))
        insert(p * 2, l, mid, i);
    else if (better(i, t[p], r))
        insert(p * 2 + 1, mid + 1, r, i);
}
void cover(int p, int l, int r, int i)
{
    if (s[i].l <= l && r <= s[i].r)
    {
        insert(p, l, r, i);
        return;
    }
    int mid = (l + r) / 2;
    if (s[i].l <= mid)
        cover(p * 2, l, mid, i);
    if (s[i].r > mid)
        cover(p * 2 + 1, mid + 1, r, i);
}
int query(int p, int l, int r, int x)
{
    if (l == r)
        return t[p];
    int mid = (l + r) / 2;
    int i = x <= mid ? query(p * 2, l, mid, x) : query(p * 2 + 1, mid + 1, r, x);
    return better(i, t[p], x) ? i : t[p];
}
int main()
{
    int n, M, q;
    cin >> n >> M >> q;
    for (int i = 1; i <= n; ++i)
    {
        int l, r;
        long long u, v;
        scanf("%d%lld%d%lld", &l, &u, &r, &v);
        if (l == r)
            s[i] = {l, r, 0, max(u, v), 1};
        else
            s[i] = {l, r, v - u, r * u - l * v, r - l};
        cover(1, 0, M, i);
    }
    while (q--)
    {
        int x;
        scanf("%d", &x);
        int i = query(1, 0, M, x);
        if (!i)
            puts("0 0");
        else
        {
            long long u = s[i].num(x), d = s[i].d;
            printf("%d %lld\n", i, u / d - (u % d < 0));
        }
    }
}
