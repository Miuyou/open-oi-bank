#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
int dfn[N], low[N], id[N], st[N];
int tim, top, cnt;
void dfs(int x)
{
    dfn[x] = low[x] = ++tim;
    st[++top] = x;
    for (int y : v[x])
    {
        if (!dfn[y])
        {
            dfs(y);
            low[x] = min(low[x], low[y]);
        }
        else if (!id[y])
        {
            low[x] = min(low[x], dfn[y]);
        }
    }
    if (dfn[x] != low[x])
        return;
    cnt++;
    while (true)
    {
        int y = st[top--];
        id[y] = cnt;
        if (y == x)
            break;
    }
}
void ban(int x, int y)
{
    v[x].push_back(y ^ 1);
    v[y].push_back(x ^ 1);
}
bool solve(int n)
{
    for (int i = 2; i <= 2 * n + 1; ++i)
    {
        if (!dfn[i])
            dfs(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (id[2 * i] == id[2 * i + 1])
            return false;
    }
    return true;
}
int value(int x)
{
    return id[2 * x + 1] < id[2 * x];
}
int n;
int code(int x, int b)
{
    return abs(x) + n * ((x < 0) ^ b);
}
bool check(vector<int> &a, vector<int> &b)
{
    int len = min(a.size(), b.size());
    for (int i = 0; i < len; ++i)
    {
        int x = a[i], y = b[i];
        if (x == y)
            continue;
        for (int p = 0; p <= 1; ++p)
        {
            for (int q = 0; q <= 1; ++q)
            {
                if (abs(x) == abs(y) && p != q)
                    continue;
                if (code(x, p) > code(y, q))
                    ban(2 * abs(x) + p, 2 * abs(y) + q);
            }
        }
        return true;
    }
    return a.size() <= b.size();
}
int main()
{
    int m;
    cin >> n >> m;
    vector<int> a;
    for (int i = 1; i <= m; ++i)
    {
        int k;
        scanf("%d", &k);
        vector<int> b(k);
        for (int &x : b)
            scanf("%d", &x);
        if (!check(a, b))
        {
            cout << "NO";
            return 0;
        }
        swap(a, b);
    }
    if (!solve(n))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d", value(i));
}
