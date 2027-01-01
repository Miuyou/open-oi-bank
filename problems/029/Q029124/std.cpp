#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int tr[N][26], tot, fail[N], out[N], que[N];
int d[N], last[N], ans[N];
vector<int> ed[N];
string s;
void insert(int id)
{
    int x = 0;
    for (char ch : s)
    {
        int c = ch - 'a';
        if (!tr[x][c])
            tr[x][c] = ++tot;
        x = tr[x][c];
    }
    ed[x].push_back(id);
}
void build()
{
    int l = 1, r = 0;
    for (int c = 0; c < 26; ++c)
        if (tr[0][c])
            que[++r] = tr[0][c];
    while (l <= r)
    {
        int x = que[l++], f = fail[x];
        out[x] = ed[f].empty() ? out[f] : f;
        for (int c = 0; c < 26; ++c)
        {
            int y = tr[x][c];
            if (y)
            {
                fail[y] = tr[f][c];
                que[++r] = y;
            }
            else
                tr[x][c] = tr[f][c];
        }
    }
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> d[i] >> s;
        insert(i);
    }
    build();
    cin >> s;
    int x = 0;
    for (int p = 1; p <= (int)s.size(); ++p)
    {
        x = tr[x][s[p - 1] - 'a'];
        int cnt = 0;
        for (int y = x; y; y = out[y])
            for (int i : ed[y])
                ans[++cnt] = i;
        cout << cnt;
        for (int k = 1; k <= cnt; ++k)
        {
            int i = ans[k];
            cout << ' ' << i << ' ' << last[d[i]];
        }
        cout << '\n';
        for (int k = 1; k <= cnt; ++k)
            last[d[ans[k]]] = p;
    }
}
