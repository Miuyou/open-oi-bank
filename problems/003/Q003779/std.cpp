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
int ed[N], w[N], l[N], r[N], tim;
long long bit[N];
vector<int> v[N];
void dfs(int x)
{
    l[x] = ++tim;
    for (int y : v[x])
        dfs(y);
    r[x] = tim;
}
void add(int x, int c)
{
    for (; x <= tim; x += x & -x)
        bit[x] += c;
}
long long get(int x)
{
    long long ans = 0;
    for (; x; x -= x & -x)
        ans += bit[x];
    return ans;
}
void change(int x, int c)
{
    add(l[x], c);
    add(r[x] + 1, -c);
}
int main()
{
    int n, m;
    cin >> n >> m;
    string s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s >> w[i];
        ed[i] = insert(s);
    }
    build();
    for (int i = 1; i <= tot; ++i)
        v[fail[i]].push_back(i);
    dfs(0);
    for (int i = 1; i <= n; ++i)
        change(ed[i], w[i]);
    while (m--)
    {
        int op;
        cin >> op;
        if (op == 1)
        {
            int i, k;
            cin >> i >> k;
            change(ed[i], k - w[i]);
            w[i] = k;
        }
        else
        {
            cin >> s;
            int x = 0;
            long long ans = 0;
            for (char c : s)
            {
                x = tr[x][c - 'a'];
                ans += get(l[x]);
            }
            cout << ans << "\n";
        }
    }
}
