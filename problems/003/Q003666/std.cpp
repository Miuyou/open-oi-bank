#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const int M = 24000 + 10;
int x[M], y[M], w[M], k;
long long d[N];
void add(int u, int v, int z)
{
    k++;
    x[k] = u;
    y[k] = v;
    w[k] = z;
}
int main()
{
    int n, m;
    string s;
    cin >> n >> m >> s;
    for (int i = 1; i <= n; ++i)
    {
        char c = s[i - 1];
        int l = c == '?' ? 0 : c - '0';
        int r = c == '?' ? 9 : c - '0';
        add(i - 1, i, l);
        add(i, i - 1, -r);
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r, a, b;
        cin >> l >> r >> a >> b;
        add(l - 1, r, a);
        add(r, l - 1, -b);
    }
    for (int i = 0; i <= n; ++i)
    {
        bool ok = true;
        for (int j = 1; j <= k; ++j)
        {
            if (d[y[j]] >= d[x[j]] + w[j])
                continue;
            d[y[j]] = d[x[j]] + w[j];
            ok = false;
        }
        if (ok)
            break;
        if (i == n || d[0] > 0)
        {
            cout << "NO";
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << d[i] - d[i - 1];
}
