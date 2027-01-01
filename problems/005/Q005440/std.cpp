#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n;
vector<int> v[N];
void read()
{
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        cin >> x >> y;
        v[x].push_back(y);
        v[y].push_back(x);
    }
}

int l[N], r[N], tot;
long long c[N];
void dfs(int x, int fa)
{
    l[x] = ++tot;
    for (int y : v[x])
        if (y != fa)
            dfs(y, x);
    r[x] = tot;
}
long long sum(int x)
{
    long long s = 0;
    for (; x; x -= x & -x)
        s += c[x];
    return s;
}
int main()
{
    int q;
    cin >> n >> q;
    read();
    dfs(1, 0);
    while (q--)
    {
        int op, x, w;
        cin >> op >> x;
        if (op == 1)
        {
            cin >> w;
            for (int i = l[x]; i <= n; i += i & -i)
                c[i] += w;
        }
        else
            cout << sum(r[x]) - sum(l[x]) << "\n";
    }
}
