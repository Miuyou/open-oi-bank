#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
int x[M], y[M], id[N], cnt[N];
char s[N];
int main()
{
    int n, m;
    cin >> n >> m >> (s + 1);
    int k = count(s + 1, s + n + 1, '1');
    for (int i = 1; i <= m; ++i)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        x[i] = a;
        y[i] = b;
        if (s[a] == '1')
            id[b] = id[b] ? -1 : a;
        if (s[b] == '1')
            id[a] = id[a] ? -1 : b;
    }
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '0' && id[i] >= 0)
            ++cnt[id[i]];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (s[i] == '0')
            continue;
        long long c = cnt[0] + cnt[i];
        ans += c * (c - 1) / 2;
    }
    for (int i = 1; i <= m; ++i)
    {
        if (s[x[i]] == '1' || s[y[i]] == '1')
            continue;
        int a = id[x[i]], b = id[y[i]];
        if (a < 0 || b < 0)
            continue;
        if (!a && !b)
            ans -= k;
        else if (!a || !b || a == b)
            --ans;
    }
    cout << ans;
}
