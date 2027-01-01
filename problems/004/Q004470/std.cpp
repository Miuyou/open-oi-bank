#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct Best
{
    long long val, cnt;
    void put(long long x, long long c)
    {
        if (!cnt || x > val)
            val = x, cnt = c;
        else if (x == val)
            cnt += c;
    }
} f[N][2], g[2];
char s[N];
long long sum[N];
int main()
{
    int n;
    scanf("%d%s", &n, s + 1);
    for (int i = 1, x; i <= n; ++i)
    {
        scanf("%d", &x);
        sum[i] = sum[i - 1] + x;
    }
    for (int i = n; i > 1; --i)
    {
        for (int j = 0; j < 2; ++j)
            f[i][j] = f[i + 1][j];
        f[i][s[i] == 'R'].put(sum[i], 1);
    }
    for (int i = 1; i < n; ++i)
    {
        g[s[i] == 'R'].put(-sum[i - 1], 1);
        Best ans = {};
        for (int j = 0; j < 2; ++j)
        {
            Best a = g[j], b = f[i + 1][1 - j];
            if (a.cnt && b.cnt)
                ans.put(a.val + b.val, a.cnt * b.cnt);
        }
        printf("%lld %lld\n", ans.val, ans.cnt);
    }
}
