#include <bits/stdc++.h>
using namespace std;
const int N = 600000 + 10;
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
const int M = 200000 + 10;
int ch[M][2], nodes = 1, tot;
vector<int> items[M];
void insert_word(string &s, int z)
{
    int p = 1;
    for (char c : s)
    {
        int t = c - '0';
        if (!ch[p][t])
            ch[p][t] = ++nodes;
        p = ch[p][t];
    }
    items[p].push_back(z);
}
void build(int p, int last)
{
    for (int x : items[p])
    {
        int z = 2 * (++tot) + 1;
        if (last)
        {
            ban(x, last);
            ban(last, z ^ 1);
        }
        ban(x, z ^ 1);
        last = z;
    }
    for (int i = 0; i <= 1; ++i)
    {
        if (ch[p][i])
            build(ch[p][i], last);
    }
}
int main()
{
    int n;
    cin >> n;
    tot = n;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j <= 1; ++j)
        {
            string s;
            cin >> s;
            insert_word(s, 2 * i + j);
        }
    }
    build(1, 0);
    if (!solve(tot))
    {
        cout << "NO";
        return 0;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d", value(i));
}
