#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
char s[N];
int f[N], g[N], last[N], pre[N];
int main()
{
    cin >> (s + 1);
    int n = int(strlen(s + 1));
    for (int i = 2, j = 0; i <= n; ++i)
    {
        while (j && s[j + 1] != s[i])
            j = f[j];
        if (s[j + 1] == s[i])
            ++j;
        f[i] = j;
        if (j)
            g[i] = g[j] ? g[j] : j;
    }
    for (int i = 1; i <= n; ++i)
    {
        int k = g[i];
        if (!k)
        {
            puts("0 0");
            continue;
        }
        int j = last[k];
        printf("%d %d\n", k, j == i - k ? pre[k] : j);
        pre[k] = j;
        last[k] = i;
    }
}
