#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, m[2], nxt[N], f[N];
bool hit[2][N];
string s;

void match(int k, string t)
{
    m[k] = t.size();
    t = " " + t;
    for (int i = 2, j = 0; i <= m[k]; ++i)
    {
        while (j && t[j + 1] != t[i])
            j = nxt[j];
        if (t[j + 1] == t[i])
            ++j;
        nxt[i] = j;
    }
    for (int i = 1, j = 0; i <= n; ++i)
    {
        while (j && t[j + 1] != s[i])
            j = nxt[j];
        if (t[j + 1] == s[i])
            ++j;
        if (j == m[k])
        {
            hit[k][i] = true;
            j = nxt[j];
        }
    }
}

int main()
{
    string a, b;
    cin >> s >> a >> b;
    n = s.size();
    s = " " + s;
    match(0, a);
    match(1, b);
    int x = n, y = n;
    for (int mask = 1; mask <= 3; ++mask)
    {
        int cost = mask == 3 ? 2 : 1;
        for (int i = 1; i <= n; ++i)
        {
            f[i] = f[i - 1] + 2;
            for (int j = 0; j < 2; ++j)
            {
                if ((mask >> j & 1) && hit[j][i])
                    f[i] = min(f[i], f[i - m[j]] + cost);
            }
        }
        int len = 0;
        for (int j = 0; j < 2; ++j)
            if (mask >> j & 1)
                len += m[j];
        x = min(x, len + f[n]);
        y = min(y, f[n]);
    }
    cout << x + 2 << " " << y + 2 << "\n";
    return 0;
}
