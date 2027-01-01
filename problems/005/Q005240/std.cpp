#include <bits/stdc++.h>
using namespace std;
const int N = 800010;
int c[N][3], tag[N], sum[3];
void up(int p)
{
    for (int i = 0; i < 3; ++i)
        c[p][i] = c[p * 2][i] + c[p * 2 + 1][i];
}
void build(int p, int l, int r)
{
    tag[p] = -1;
    if (l == r)
    {
        int x;
        cin >> x;
        c[p][x] = 1;
        return;
    }
    int m = (l + r) / 2;
    build(p * 2, l, m);
    build(p * 2 + 1, m + 1, r);
    up(p);
}
void put(int p, int len, int x)
{
    tag[p] = x;
    for (int i = 0; i < 3; ++i)
        c[p][i] = i == x ? len : 0;
}
void push(int p, int l, int r)
{
    if (tag[p] < 0)
        return;
    int m = (l + r) / 2;
    put(p * 2, m - l + 1, tag[p]);
    put(p * 2 + 1, r - m, tag[p]);
    tag[p] = -1;
}
void work(int p, int l, int r, int x, int y, int d)
{
    if (x <= l && r <= y)
    {
        if (d == -1)
            for (int i = 0; i < 3; ++i)
                sum[i] += c[p][i];
        else
            put(p, r - l + 1, d);
        return;
    }
    push(p, l, r);
    int m = (l + r) / 2;
    if (x <= m)
        work(p * 2, l, m, x, y, d);
    if (y > m)
        work(p * 2 + 1, m + 1, r, x, y, d);
    up(p);
}
void print(int p, int l, int r)
{
    if (l == r)
    {
        for (int i = 0; i < 3; ++i)
            if (c[p][i])
                cout << (l == 1 ? "" : " ") << i;
        return;
    }
    push(p, l, r);
    int m = (l + r) / 2;
    print(p * 2, l, m);
    print(p * 2 + 1, m + 1, r);
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, 1, n);
    while (q--)
    {
        int l, r, x;
        cin >> l >> r >> x;
        fill(sum, sum + 3, 0);
        work(1, 1, n, l, r, -1);
        for (int i = 0; i < 3; ++i)
        {
            int y = (x + i) % 3;
            if (sum[y])
                work(1, 1, n, l, l + sum[y] - 1, y);
            l += sum[y];
        }
    }
    print(1, 1, n);
}
