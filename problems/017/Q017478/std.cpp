#include <bits/stdc++.h>
using namespace std;
const int N = 300010, mod = 998244353;
int tr[N][26], fa[N], ch[N], g[N];
int main()
{
    string s;
    cin >> s;
    int p = 0, tot = 0;
    g[0] = 1;
    for (char c : s)
    {
        int x = c - 'a', f = g[p];
        if (p && ch[p] == x)
            p = fa[p];
        else
        {
            if (!tr[p][x])
            {
                tr[p][x] = ++tot;
                fa[tot] = p;
                ch[tot] = x;
            }
            p = tr[p][x];
        }
        g[p] = (g[p] + f) % mod;
    }
    cout << g[p];
}
