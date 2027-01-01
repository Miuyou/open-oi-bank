#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int nxt[N][26], pre[N][26];
char s[N];

int main()
{
    int q;
    cin >> (s + 1) >> q;
    int n = strlen(s + 1);
    fill(nxt[n], nxt[n] + 26, n + 1);
    for (int i = n; i >= 1; --i)
    {
        copy(nxt[i], nxt[i] + 26, nxt[i - 1]);
        nxt[i - 1][s[i] - 'a'] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        copy(pre[i], pre[i] + 26, pre[i + 1]);
        pre[i + 1][s[i] - 'a'] = i;
    }
    while (q--)
    {
        int l, r;
        string u, v;
        cin >> l >> r >> u >> v;
        int x = l - 1, y = r + 1;
        for (char c : u)
        {
            x = nxt[x][c - 'a'];
            if (x > r)
                break;
        }
        for (int i = (int)v.size() - 1; i >= 0; --i)
        {
            y = pre[y][v[i] - 'a'];
            if (y < l)
                break;
        }
        cout << max(0, y - x) << '\n';
    }
}
