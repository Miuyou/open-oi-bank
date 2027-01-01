#include <bits/stdc++.h>
using namespace std;
char a[500010], f[500010];
int main()
{
    string s;
    cin >> s;
    int n = s.size(), t = 0;
    f[n] = 'z';
    for (int i = n - 1; i >= 0; --i)
        f[i] = min(f[i + 1], s[i]);
    for (int i = 0; i < n; ++i)
    {
        a[++t] = s[i];
        while (t && a[t] <= f[i + 1])
            putchar(a[t--]);
    }
}
