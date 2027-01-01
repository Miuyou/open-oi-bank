#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N][2], h[N], v[N], tot, cnt;
void up(int x)
{
    h[x] = max(h[c[x][0]], h[c[x][1]]) + 1;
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
int insert(int x, int k)
{
    if (!x)
    {
        v[++tot] = k;
        h[tot] = 1;
        return tot;
    }
    if (v[x] == k)
        return x;
    int d = k > v[x];
    c[x][d] = insert(c[x][d], k);
    up(x);
    if (h[c[x][d]] - h[c[x][d ^ 1]] <= 1)
        return x;
    int y = c[x][d];
    if (h[c[y][d ^ 1]] > h[c[y][d]])
        c[x][d] = turn(y, d ^ 1);
    return turn(x, d);
}
int main()
{
    int n, root = 0;
    cin >> n;
    while (n--)
    {
        int x;
        scanf("%d", &x);
        cnt = 0;
        root = insert(root, x);
        printf("%d %d %d\n", v[root], h[root], cnt);
    }
}
