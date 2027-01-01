#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int n, tot, cnt, top, dfn[N], low[N], st[N], col[N];
vector<int> v[N];
void dfs(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!col[y])
            low[x] = min(low[x], dfn[y]);
    }
    if (dfn[x] == low[x])
    {
        ++cnt;
        while (1)
        {
            int y = st[top--];
            col[y] = cnt;
            if (y == x)
                break;
        }
    }
}

int a[N];
bool check(int d)
{
    tot = cnt = top = 0;
    for (int i = 0; i < 2 * n; ++i)
    {
        v[i].clear();
        dfn[i] = col[i] = 0;
    }
    for (int i = 0; i < 2 * n; ++i)
        for (int j = i + 1; j < 2 * n; ++j)
            if (i / 2 != j / 2 && abs(a[i] - a[j]) < d)
            {
                v[i].push_back(j ^ 1);
                v[j].push_back(i ^ 1);
            }
    for (int i = 0; i < 2 * n; ++i)
        if (!dfn[i])
            dfs(i);
    for (int i = 0; i < 2 * n; i += 2)
        if (col[i] == col[i + 1])
            return false;
    return true;
}
int main()
{
    cin >> n;
    for (int i = 0; i < 2 * n; ++i)
        cin >> a[i];
    int l = 0, r = 1000000000;
    while (l < r)
    {
        int mid = (l + r + 1) / 2;
        if (check(mid))
            l = mid;
        else
            r = mid - 1;
    }
    cout << l;
}
