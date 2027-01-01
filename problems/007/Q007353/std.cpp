#include <bits/stdc++.h>
using namespace std;
const int N = 200005, P = 998244353;
int n, ch[N][3], len[N], fail[N], dif[N], sl[N], val[N], f[N], w[N];
int tot = 1, last;
string s;
int get(int u, int i)
{
    while (s[i - len[u] - 1] != s[i])
        u = fail[u];
    return u;
}
int main()
{
    cin >> n >> s;
    s = "#" + s;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    len[1] = -1;
    fail[0] = 1;
    fail[1] = 1;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int c = s[i] - 'a', u = get(last, i);
        if (!ch[u][c])
        {
            int v = ++tot;
            len[v] = len[u] + 2;
            fail[v] = len[v] == 1 ? 0 : ch[get(fail[u], i)][c];
            dif[v] = len[v] - len[fail[v]];
            sl[v] = dif[v] == dif[fail[v]] ? sl[fail[v]] : fail[v];
            ch[u][c] = v;
        }
        last = ch[u][c];
        for (int v = last; len[v] > 0; v = sl[v])
        {
            val[v] = f[i - len[sl[v]] - dif[v]];
            if (dif[v] == dif[fail[v]])
                val[v] = (val[v] + val[fail[v]]) % P;
            f[i] = (f[i] + val[v]) % P;
        }
        f[i] = 1LL * f[i] * w[i] % P;
    }
    cout << f[n] << '\n';
    return 0;
}
