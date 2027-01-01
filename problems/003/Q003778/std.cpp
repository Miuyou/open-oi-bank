#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int tr[N][26], fail[N], q[N], tot;
int insert(const string &s)
{
    int x = 0;
    for (char c : s)
    {
        int k = c - 'a';
        if (!tr[x][k])
            tr[x][k] = ++tot;
        x = tr[x][k];
    }
    return x;
}
void build()
{
    int l = 1, r = 0;
    for (int i = 0; i < 26; ++i)
        if (tr[0][i])
            q[++r] = tr[0][i];
    while (l <= r)
    {
        int x = q[l++];
        for (int i = 0; i < 26; ++i)
        {
            int y = tr[x][i];
            if (y)
            {
                fail[y] = tr[fail[x]][i];
                q[++r] = y;
            }
            else
                tr[x][i] = tr[fail[x]][i];
        }
    }
}
bool bad[N];
int color[N], f[N];
bool dfs(int x)
{
    color[x] = 1;
    for (int i = 0; i < 2; ++i)
    {
        int y = tr[x][i];
        if (bad[y])
            continue;
        if (color[y] == 1)
            return true;
        if (!color[y] && dfs(y))
            return true;
        f[x] = max(f[x], f[y] + 1);
    }
    color[x] = 2;
    return false;
}
int main()
{
    int n;
    string s;
    cin >> n;
    while (n--)
    {
        cin >> s;
        bad[insert(s)] = true;
    }
    build();
    for (int i = 1; i <= tot; ++i)
        bad[q[i]] |= bad[fail[q[i]]];
    cout << (dfs(0) ? -1 : f[0]);
}
