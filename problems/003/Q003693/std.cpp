#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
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
struct chord
{
    int l, r;
    void read()
    {
        scanf("%d%d", &l, &r);
        if (l > r)
            swap(l, r);
    }
    bool inside(int x)
    {
        return l < x && x < r;
    }
    bool cross(chord b)
    {
        if (l == b.l || l == b.r || r == b.l || r == b.r)
            return true;
        return inside(b.l) != inside(b.r);
    }
} a[N][2];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        a[i][0].read();
        a[i][1].read();
        for (int j = 1; j < i; ++j)
        {
            for (int x = 0; x <= 1; ++x)
            {
                for (int y = 0; y <= 1; ++y)
                {
                    if (a[i][x].cross(a[j][y]))
                        ban(2 * i + x, 2 * j + y);
                }
            }
        }
    }
    if (!solve(n))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d", value(i));
}
