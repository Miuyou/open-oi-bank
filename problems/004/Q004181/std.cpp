#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int tr[N][26], fa[N], len[N], tot = 1;
int split(int p, int c)
{
    int q = tr[p][c];
    if (len[q] == len[p] + 1)
        return q;
    int y = ++tot;
    len[y] = len[p] + 1;
    fa[y] = fa[q];
    memcpy(tr[y], tr[q], sizeof(tr[q]));
    while (p && tr[p][c] == q)
    {
        tr[p][c] = y;
        p = fa[p];
    }
    fa[q] = y;
    return y;
}
int extend(int p, int c)
{
    if (tr[p][c])
        return split(p, c);
    int x = ++tot;
    len[x] = len[p] + 1;
    while (p && !tr[p][c])
    {
        tr[p][c] = x;
        p = fa[p];
    }
    fa[x] = p ? split(p, c) : 1;
    return x;
}
int pre[N];
char ch[N];
queue<int> q;
int main()
{
    int n, k;
    cin >> n >> k;
    while (n--)
    {
        string s;
        cin >> s;
        int x = 1;
        for (char c : s)
            x = extend(x, c - 'a');
    }
    q.push(1);
    while (!q.empty())
    {
        int x = q.front();
        q.pop();
        for (int i = 0; i < k; ++i)
        {
            int y = tr[x][i];
            if (!y)
            {
                string ans(1, 'a' + i);
                while (x != 1)
                {
                    ans += ch[x];
                    x = pre[x];
                }
                reverse(ans.begin(), ans.end());
                cout << ans;
                return 0;
            }
            if (pre[y])
                continue;
            pre[y] = x;
            ch[y] = 'a' + i;
            q.push(y);
        }
    }
}
