#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int n, m, a[N], to[N][4], d[N], st[N];
void scan(int x, int step, int len, int dir)
{
    int t = 0;
    for (int i = 0; i < len; ++i, x += step)
    {
        while (t && a[st[t]] < a[x])
        {
            to[st[t]][dir] = x;
            --t;
        }
        st[++t] = x;
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n * m; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        scan((i - 1) * m + 1, 1, m, 0);
        scan(i * m, -1, m, 1);
    }
    for (int j = 1; j <= m; ++j)
    {
        scan(j, m, n, 2);
        scan((n - 1) * m + j, -m, n, 3);
    }
    queue<int> q;
    fill(d + 1, d + n * m + 1, -1);
    d[1] = 0;
    q.push(1);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        auto visit = [&](int y)
        {
            if (y && d[y] == -1)
            {
                d[y] = d[x] + 1;
                q.push(y);
            }
        };
        if (x > m)
            visit(x - m);
        if (x + m <= n * m)
            visit(x + m);
        if ((x - 1) % m)
            visit(x - 1);
        if (x % m)
            visit(x + 1);
        for (int y : to[x])
            visit(y);
    }
    cout << d[n * m];
}
