#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int c[N][2], h[N], v[N], w[N], tot;
long long sum[N];
void up(int x)
{
    h[x] = max(h[c[x][0]], h[c[x][1]]) + 1;
    sum[x] = sum[c[x][0]] + sum[c[x][1]] + w[x];
}
int turn(int x, int d)
{
    int y = c[x][d];
    c[x][d] = c[y][d ^ 1];
    c[y][d ^ 1] = x;
    up(x);
    up(y);
    return y;
}
int change(int x, int k, int a)
{
    if (!x)
    {
        v[++tot] = k;
        w[tot] = a;
        up(tot);
        return tot;
    }
    if (k == v[x])
    {
        w[x] = a;
        up(x);
        return x;
    }
    int d = k > v[x];
    c[x][d] = change(c[x][d], k, a);
    up(x);
    int y = c[x][d];
    if (h[y] - h[c[x][d ^ 1]] <= 1)
        return x;
    if (h[c[y][d ^ 1]] > h[c[y][d]])
        c[x][d] = turn(y, d ^ 1);
    return turn(x, d);
}
void page(int x, long long t)
{
    while (x)
    {
        long long a = sum[c[x][0]];
        if (t <= a)
            x = c[x][0];
        else if (t <= a + w[x])
        {
            printf("%d %lld\n", v[x], t - a);
            return;
        }
        else
        {
            t -= a + w[x];
            x = c[x][1];
        }
    }
    puts("0 0");
}
void item(int x, int k)
{
    long long a = 0;
    while (x)
    {
        if (v[x] == k)
        {
            if (!w[x])
                break;
            a += sum[c[x][0]];
            printf("%lld %lld\n", a + 1, a + w[x]);
            return;
        }
        int d = k > v[x];
        if (d)
            a += sum[c[x][0]] + w[x];
        x = c[x][d];
    }
    puts("0 0");
}
int main()
{
    int q, root = 0;
    cin >> q;
    while (q--)
    {
        int op, x, a;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d", &x, &a);
            root = change(root, x, a);
        }
        if (op == 2)
        {
            long long t;
            scanf("%lld", &t);
            page(root, t);
        }
        if (op == 3)
        {
            scanf("%d", &x);
            item(root, x);
        }
    }
}
