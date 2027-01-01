#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int tr[N][26], fail[N], dep[N], cnt[N], len[N], tot;
long long f[N];
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        string s;
        cin >> s;
        int u = 0;
        for (char c : s)
        {
            int x = c - 'a';
            if (!tr[u][x])
            {
                tr[u][x] = ++tot;
                dep[tot] = dep[u] + 1;
            }
            u = tr[u][x];
        }
        ++cnt[u];
    }
    queue<int> q;
    for (int i = 0; i < 26; ++i)
        if (tr[0][i])
            q.push(tr[0][i]);
    while (!q.empty())
    {
        int u = q.front(), v = fail[u], b = cnt[u];
        q.pop();
        f[u] = f[v] + b * (1LL * dep[u] * cnt[v] - len[v]);
        len[u] = len[v] + b * dep[u];
        cnt[u] += cnt[v];
        for (int i = 0; i < 26; ++i)
        {
            int x = tr[u][i];
            if (x)
            {
                fail[x] = tr[v][i];
                q.push(x);
            }
            else
                tr[u][i] = tr[v][i];
        }
    }
    string t;
    cin >> t;
    int u = 0;
    long long ans = 0;
    for (char c : t)
    {
        u = tr[u][c - 'a'];
        ans += f[u];
    }
    cout << ans;
}
