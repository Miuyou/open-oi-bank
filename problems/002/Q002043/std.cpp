#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
char s[N];
int pre[N], suf[N], pw[N];
int main()
{
    int n, k, m;
    scanf("%d%d%d%s", &n, &k, &m, s + 1);
    pw[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        pre[i] = (10LL * pre[i - 1] + s[i] - '0') % m;
        pw[i] = 10LL * pw[i - 1] % m;
    }
    for (int i = n; i; --i)
        suf[i] = (1LL * (s[i] - '0') * pw[n - i] + suf[i + 1]) % m;
    int cnt = 0, pos = -1;
    for (int l = 1; l + k - 1 <= n; ++l)
    {
        int r = l + k - 1;
        if (n - k > 1 && s[l == 1 ? k + 1 : 1] == '0')
            continue;
        if ((1LL * pre[l - 1] * pw[n - r] + suf[r + 1]) % m)
            continue;
        if (pos == -1)
            pos = l;
        ++cnt;
    }
    cout << cnt << ' ' << pos;
}
