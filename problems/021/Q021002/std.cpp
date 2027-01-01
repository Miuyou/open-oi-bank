#include <bits/stdc++.h>
using namespace std;
const int N = 300010, M = 2000010;
int n, m, a[M], p[N], l[N], g[N], q[N], cnt;
bool used[N], done[N];
int get(int i, int j)
{
    return a[(p[i] - 1) * m + j];
}
void push(int j)
{
    if (!used[j] && (!l[j] || !g[j]))
    {
        used[j] = 1;
        q[++cnt] = j;
    }
}
void change(int i, int d)
{
    for (int j = 1; j <= m; ++j)
    {
        int x = get(i, j), y = get(i + 1, j);
        if (x < y)
            l[j] += d;
        if (x > y)
            g[j] += d;
        if (d < 0)
            push(j);
    }
}
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n * m; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i < n; ++i)
        change(i, 1);
    for (int j = 1; j <= m; ++j)
        push(j);
    for (int t = 1; t <= cnt; ++t)
    {
        int j = q[t];
        for (int i = 1; i < n; ++i)
        {
            if (done[i] || get(i, j) == get(i + 1, j))
                continue;
            done[i] = 1;
            change(i, -1);
        }
    }
    for (int i = 1; i < n; ++i)
    {
        if (!done[i] && p[i] > p[i + 1])
        {
            cout << -1;
            return 0;
        }
    }
    cout << cnt;
}
