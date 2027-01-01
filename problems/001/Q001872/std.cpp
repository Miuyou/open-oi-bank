#include <bits/stdc++.h>
using namespace std;
const int N = 500 + 10;
const int P = 1000000007;
int ch[N][2], f[2][N], tot;
bool ed[N];
int main()
{
    int n;
    cin >> n;
    string s;
    for (int i = 0; i < n; ++i)
    {
        cin >> s;
        int x = 0;
        for (char c : s)
        {
            int v = c - '0';
            if (!ch[x][v])
                ch[x][v] = ++tot;
            x = ch[x][v];
        }
        ed[x] = true;
    }
    cin >> s;
    int p = 0;
    f[0][0] = 1;
    for (char c : s)
    {
        int q = p ^ 1;
        for (int x = 0; x <= tot; ++x)
            f[q][x] = 0;
        for (int x = 0; x <= tot; ++x)
        {
            if (!f[p][x])
                continue;
            for (int j = 0; j < 2; ++j)
            {
                if (c != '?' && c != '0' + j)
                    continue;
                int y = ch[x][j];
                if (!y)
                    continue;
                if (ed[y])
                    y = 0;
                f[q][y] = (f[q][y] + f[p][x]) % P;
            }
        }
        p = q;
    }
    cout << f[p][0];
}
