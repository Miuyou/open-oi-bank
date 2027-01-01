#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
int ch[N][26], dep[N], cnt[N], leaf[N], tot;
bool child[N];
int main()
{
    int n, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        int u = 0;
        for (char x : s)
        {
            int c = x - 'a';
            if (!ch[u][c])
            {
                int v = ++tot;
                ch[u][c] = v;
                child[u] = true;
                dep[v] = dep[u] + 1;
                ++cnt[dep[v]];
                m = max(m, dep[v]);
            }
            u = ch[u][c];
        }
    }
    for (int i = 1; i <= tot; ++i)
        if (!child[i])
            ++leaf[dep[i]];
    int old = 0, k = 0;
    for (int d = 1; d <= m; ++d)
    {
        while (k < old + cnt[d])
        {
            cout << d << " ";
            ++k;
        }
        old += leaf[d];
    }
    while (k < n)
    {
        cout << -1 << " ";
        ++k;
    }
    cout << "\n";
}
