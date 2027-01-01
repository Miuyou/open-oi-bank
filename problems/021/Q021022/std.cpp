#include <bits/stdc++.h>
using namespace std;
const int N = 16, M = 1 << N;
int bad[N], f[M];
bool ok[M];
string s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> s[i];
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < i; ++j)
        {
            for (int k = 0; k < m; ++k)
            {
                char x = s[i][k], y = s[j][k];
                if (x != '?' && y != '?' && x != y)
                {
                    bad[i] |= 1 << j;
                    bad[j] |= 1 << i;
                    break;
                }
            }
        }
    }
    ok[0] = true;
    int all = (1 << n) - 1;
    for (int mask = 1; mask <= all; ++mask)
    {
        int i = __builtin_ctz(mask), t = mask & (mask - 1);
        ok[mask] = ok[t] && !(bad[i] & t);
    }
    for (int mask = 1; mask <= all; ++mask)
    {
        int bit = mask & -mask, t = mask ^ bit;
        f[mask] = n;
        for (int v = t;; v = (v - 1) & t)
        {
            int a = v | bit;
            if (ok[a])
                f[mask] = min(f[mask], 1 + f[mask ^ a]);
            if (!v)
                break;
        }
    }
    int b = 0;
    while ((1 << b) < f[all])
        ++b;
    cout << b;
}
