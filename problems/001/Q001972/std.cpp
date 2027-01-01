#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
const int mod = 1000000007;
bool bad[N];
void sieve(int n)
{
    bad[0] = bad[1] = true;
    for (int i = 2; i <= n / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= n; j += i)
            bad[j] = true;
    }
}
int f[200010], g[200010];
char s[200010];
int main()
{
    int b;
    scanf("%d%s", &b, s + 1);
    int n = strlen(s + 1);
    sieve(b);
    fill(f + 1, f + n + 1, n + 1);
    g[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        if (f[i] > n || s[i + 1] == '0')
            continue;
        int x = 0;
        for (int j = i + 1; j <= n; ++j)
        {
            x = x * 10 + s[j] - '0';
            if (x > b)
                break;
            if (bad[x])
                continue;
            if (f[i] + 1 < f[j])
            {
                f[j] = f[i] + 1;
                g[j] = g[i];
            }
            else if (f[i] + 1 == f[j])
            {
                g[j] += g[i];
                if (g[j] >= mod)
                    g[j] -= mod;
            }
        }
    }
    if (f[n] > n)
        cout << "-1 0";
    else
        cout << f[n] << ' ' << g[n];
}
