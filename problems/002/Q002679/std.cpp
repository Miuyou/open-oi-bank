#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N][2], h[N], v[N], cnt;
void up(int x)
{
    h[x] = max(h[c[x][0]], h[c[x][1]]) + 1;
}
int build(int l, int r)
{
    if (l > r)
        return 0;
    int x = (l + r) / 2;
    c[x][0] = build(l, x - 1);
    c[x][1] = build(x + 1, r);
    v[x] = x;
    up(x);
    return x;
}
int turn(int x, int d)
{
    int y = c[x][d];
    c[x][d] = c[y][d ^ 1];
    c[y][d ^ 1] = x;
    up(x);
    up(y);
    cnt++;
    return y;
}
int erase(int x, int k)
{
    if (!x)
        return 0;
    if (v[x] == k)
    {
        if (!c[x][0] || !c[x][1])
            return c[x][0] + c[x][1];
        int t = c[x][1];
        while (c[t][0])
            t = c[t][0];
        v[x] = v[t];
        c[x][1] = erase(c[x][1], v[x]);
    }
    else
    {
        int d = k > v[x];
        c[x][d] = erase(c[x][d], k);
    }
    up(x);
    int d = h[c[x][1]] > h[c[x][0]];
    int y = c[x][d];
    if (h[y] - h[c[x][d ^ 1]] <= 1)
        return x;
    if (h[c[y][d ^ 1]] > h[c[y][d]])
        c[x][d] = turn(y, d ^ 1);
    return turn(x, d);
}
int main()
{
    int n, q;
    cin >> n >> q;
    int root = build(1, n);
    while (q--)
    {
        int x;
        scanf("%d", &x);
        cnt = 0;
        root = erase(root, x);
        printf("%d %d %d\n", v[root], h[root], cnt);
    }
}
