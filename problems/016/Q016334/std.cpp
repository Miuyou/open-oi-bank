#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int nxt[N][26], f[19][N], d[N];
int main()
{
    int n, m, k;
    string s, p;
    cin >> n >> m >> k >> s >> p;
    for (int c = 0; c < 26; ++c)
        nxt[n][c] = nxt[n + 1][c] = n + 1;
    for (int i = n - 1; i >= 0; --i)
    {
        for (int c = 0; c < 26; ++c)
            nxt[i][c] = nxt[i + 1][c];
        nxt[i][s[i] - 'a'] = i + 1;
    }
    for (int i = 0; i <= n + 1; ++i)
    {
        int x = i;
        for (char c : p)
            x = nxt[x][c - 'a'];
        f[0][i] = x;
    }
    for (int h = 1; (1 << h) <= k; ++h)
        for (int i = 0; i <= n + 1; ++i)
            f[h][i] = f[h - 1][f[h - 1][i]];
    for (int i = 0; i < n; ++i)
    {
        int x = i;
        for (int h = 0; (1 << h) <= k; ++h)
            if (k >> h & 1)
                x = f[h][x];
        if (x > n)
            continue;
        ++d[x];
        --d[f[0][x]];
    }
    for (int i = 1; i <= n; ++i)
    {
        d[i] += d[i - 1];
        cout << d[i] << (i == n ? "\n" : " ");
    }
}
