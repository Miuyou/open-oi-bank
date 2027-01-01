#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int P = 1000000007;
int ch[N][2], tot, w[N], cnt[N], g[N];
long long f[N];
char s[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int v, x = 0;
        scanf("%s%d", s, &v);
        for (int j = 0; s[j]; ++j)
        {
            int c = s[j] - '0';
            if (!ch[x][c])
                ch[x][c] = ++tot;
            x = ch[x][c];
        }
        if (w[x] < v)
        {
            w[x] = v;
            cnt[x] = 0;
        }
        if (w[x] == v)
            cnt[x]++;
    }
    for (int i = tot; i >= 0; --i)
    {
        g[i] = 1;
        for (int c = 0; c < 2; ++c)
        {
            int x = ch[i][c];
            if (!x)
                continue;
            f[i] += f[x];
            g[i] = 1LL * g[i] * g[x] % P;
        }
        if (w[i] > f[i])
        {
            f[i] = w[i];
            g[i] = cnt[i];
        }
        else if (w[i] == f[i])
            g[i] = (g[i] + cnt[i]) % P;
    }
    cout << f[0] << " " << g[0];
}
