#include <bits/stdc++.h>
using namespace std;
const int N = 410;
vector<int> v[N];
int n, mat[N], pre[N], base[N];
bool vis[N], mark[N], bl[N];
int lca(int x, int y)
{
    fill(mark + 1, mark + n + 1, false);
    while (true)
    {
        x = base[x];
        mark[x] = true;
        if (!mat[x])
            break;
        x = pre[mat[x]];
    }
    while (!mark[base[y]])
        y = pre[mat[base[y]]];
    return base[y];
}
void trace(int x, int b, int last)
{
    while (base[x] != b)
    {
        bl[base[x]] = bl[base[mat[x]]] = true;
        pre[x] = last;
        last = mat[x];
        x = pre[mat[x]];
    }
}
bool augment(int root)
{
    queue<int> q;
    for (int i = 1; i <= n; ++i)
    {
        vis[i] = false;
        pre[i] = 0;
        base[i] = i;
    }
    vis[root] = true;
    q.push(root);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
        {
            if (base[x] == base[y] || mat[x] == y)
                continue;
            if (y == root || (mat[y] && pre[mat[y]]))
            {
                int b = lca(x, y);
                fill(bl + 1, bl + n + 1, false);
                trace(x, b, y);
                trace(y, b, x);
                for (int i = 1; i <= n; ++i)
                {
                    if (!bl[base[i]])
                        continue;
                    base[i] = b;
                    if (!vis[i])
                    {
                        vis[i] = true;
                        q.push(i);
                    }
                }
            }
            else if (!pre[y])
            {
                pre[y] = x;
                if (!mat[y])
                {
                    int z = y;
                    while (z)
                    {
                        int p = pre[z], next = mat[p];
                        mat[p] = z;
                        mat[z] = p;
                        z = next;
                    }
                    return true;
                }
                vis[mat[y]] = true;
                q.push(mat[y]);
            }
        }
    }
    return false;
}
int a[N];
int main()
{
    int m, s = 0;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        mat[i] = a[i];
        if (!a[i])
            s = i;
    }
    for (int i = 1; i <= m; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    if (!augment(s))
    {
        cout << "NO";
        return 0;
    }
    vector<int> p;
    int x = s;
    while (x)
    {
        p.push_back(x);
        int y = mat[x];
        p.push_back(y);
        x = a[y];
    }
    cout << p.size();
    for (int i : p)
        cout << " " << i;
}
