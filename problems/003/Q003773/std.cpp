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
int ed[N], len[N], lpos[N], rpos[N];
int main()
{
    int n, g;
    string s;
    cin >> n >> g;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s;
        ed[i] = insert(s);
        len[i] = s.size();
    }
    build();
    cin >> s;
    fill(lpos, lpos + tot + 1, 1000001);
    int x = 0;
    for (int i = 0; i < (int)s.size(); ++i)
    {
        x = tr[x][s[i] - 'a'];
        lpos[x] = min(lpos[x], i);
        rpos[x] = i;
    }
    for (int i = tot; i; --i)
    {
        int y = q[i], p = fail[y];
        lpos[p] = min(lpos[p], lpos[y]);
        rpos[p] = max(rpos[p], rpos[y]);
    }
    for (int i = 1; i <= n; ++i)
    {
        int d = rpos[ed[i]] - lpos[ed[i]] - len[i];
        printf("%d\n", d >= g ? d : -1);
    }
}
