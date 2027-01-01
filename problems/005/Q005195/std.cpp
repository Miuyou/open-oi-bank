#include <bits/stdc++.h>
using namespace std;
const int N = 400010;
int n, q, a[N], rt, tot, c[N][2], v[N], s[N], cnt[N];
unsigned w[N];
mt19937 gen(chrono::steady_clock::now().time_since_epoch().count());
void up(int x)
{
    s[x] = s[c[x][0]] + s[c[x][1]] + cnt[x];
}
void rotate(int &x, int t)
{
    int y = c[x][t];
    c[x][t] = c[y][t ^ 1];
    c[y][t ^ 1] = x;
    up(x);
    up(y);
    x = y;
}
void change(int &x, int k, int d)
{
    if (!x)
    {
        x = ++tot;
        v[x] = k;
        w[x] = gen();
        cnt[x] = s[x] = 1;
        return;
    }
    int t = k > v[x];
    if (v[x] != k)
    {
        change(c[x][t], k, d);
        if (w[c[x][t]] > w[x])
            rotate(x, t);
    }
    else if (cnt[x] + d)
        cnt[x] += d;
    else
    {
        if (!c[x][0] || !c[x][1])
        {
            x = c[x][0] + c[x][1];
            return;
        }
        t = w[c[x][1]] > w[c[x][0]];
        rotate(x, t);
        change(c[x][t ^ 1], k, d);
    }
    up(x);
}
void query(int x, int k, int sum)
{
    int l = s[c[x][0]], r = s[c[x][1]];
    if (k <= l)
        query(c[x][0], k, sum + r + cnt[x]);
    else if (k > l + cnt[x])
        query(c[x][1], k - l - cnt[x], sum);
    else
        printf("%d %d\n", v[x], sum + r);
}
int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        change(rt, a[i], 1);
    }
    while (q--)
    {
        int i, x;
        scanf("%d%d", &i, &x);
        change(rt, a[i], -1);
        a[i] = x;
        change(rt, x, 1);
        query(rt, (3 * n + 3) / 4, 0);
    }
}
