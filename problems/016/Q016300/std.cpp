#include <bits/stdc++.h>
using namespace std;
const int N = 3000010;
int m, q, ch[N][2], last[N], tot = 1;
void change(int x, int t)
{
    int path[31], u = 1;
    for (int i = m - 1; i >= 0; --i)
    {
        path[i] = u;
        int c = x >> i & 1;
        if (!ch[u][c])
        {
            if (!t)
                return;
            ch[u][c] = ++tot;
        }
        u = ch[u][c];
    }
    last[u] = t;
    for (int i = 0; i < m; ++i)
    {
        u = path[i];
        last[u] = max(last[ch[u][0]], last[ch[u][1]]);
    }
}
void query(int x)
{
    if (!last[1])
    {
        cout << "-1 0\n";
        return;
    }
    int u = 1, len = 0;
    for (int i = m - 1; i >= 0; --i)
    {
        int v = ch[u][x >> i & 1];
        if (!last[v])
            break;
        u = v;
        ++len;
    }
    cout << len << " " << last[u] << "\n";
}
int main()
{
    cin >> m >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, x;
        cin >> op >> x;
        if (op == 3)
            query(x);
        else
            change(x, op == 1 ? i : 0);
    }
}
