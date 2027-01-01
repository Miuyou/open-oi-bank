#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, l[N], r[N];
bool present[N];
void init()
{
    for (int i = 0; i <= n; ++i)
    {
        r[i] = i + 1;
        l[i + 1] = i;
        if (i)
            present[i] = true;
    }
}
void removeItem(int x)
{
    r[l[x]] = r[x];
    l[r[x]] = l[x];
    present[x] = false;
}
void insertItem(int x, int u, int v)
{
    r[u] = l[v] = x;
    l[x] = u;
    r[x] = v;
    present[x] = true;
}
int frontItem()
{
    return r[0] == n + 1 ? 0 : r[0];
}
vector<int> son[N];
char op[N];
int x[N], ans[N];
void dfs(int p)
{
    for (int i : son[p])
    {
        int v = op[i] == 'D' ? frontItem() : x[i];
        if (!present[v])
            v = 0;
        int a = l[v], b = r[v];
        if (v)
        {
            removeItem(v);
            if (op[i] == 'F')
                insertItem(v, 0, r[0]);
            if (op[i] == 'B')
                insertItem(v, l[n + 1], n + 1);
        }
        ans[i] = frontItem();
        dfs(i);
        if (v)
        {
            if (present[v])
                removeItem(v);
            insertItem(v, a, b);
        }
    }
}
int main()
{
    cin >> n >> q;
    init();
    for (int i = 1; i <= q; ++i)
    {
        int p;
        cin >> p >> op[i];
        if (op[i] != 'D')
            cin >> x[i];
        son[p].push_back(i);
    }
    dfs(0);
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << "\n";
}
