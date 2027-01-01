#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int a[N], mat[N];
bool ok[N], vis[N];
queue<int> q;
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    bool bad = false;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        if (a[i])
        {
            if (mat[a[i]])
                bad = true;
            mat[a[i]] = i;
        }
        else
        {
            q.push(i);
            vis[i] = true;
        }
    }
    bool add = false;
    for (int i = 1; i <= k; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        if (a[x] == y)
            ok[x] = true;
        if (!a[x] && !mat[y])
            add = true;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (a[i] && !ok[i])
            bad = true;
    }
    if (bad)
    {
        cout << "INVALID";
        return 0;
    }
    if (add)
    {
        cout << "ADD";
        return 0;
    }
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int y : v[x])
        {
            if (!mat[y])
            {
                cout << "CHANGE";
                return 0;
            }
            if (!vis[mat[y]])
            {
                vis[mat[y]] = true;
                q.push(mat[y]);
            }
        }
    }
    cout << "BEST";
}
