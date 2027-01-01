#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long s[N], t[N];
char op[N];
int main()
{
    int n, q, m, u = 0;
    scanf("%d%d%d%s", &n, &q, &m, op);
    for (int i = 0; i < q; ++i)
    {
        if (op[i] == 'U')
            ++u;
        else
        {
            ++s[u + 1];
            t[u + 1] += u;
        }
    }
    for (int i = 1; i <= u + 1; ++i)
    {
        s[i] += s[i - 1];
        t[i] += t[i - 1];
    }
    long long ans = LLONG_MAX;
    int first = 0, cnt = 0;
    for (int b = 1; b <= min(m, u + 1); ++b)
    {
        long long now = 1LL * n * (u / b) + s[u + 1];
        for (int l = 0; l <= u; l += b)
        {
            int r = min(u + 1, l + b);
            now += t[r] - t[l] - l * (s[r] - s[l]);
        }
        if (now < ans)
        {
            ans = now;
            first = b;
            cnt = 0;
        }
        if (now == ans)
            cnt += b > u ? m - u : 1;
    }
    printf("%lld %d %d\n", ans, first, cnt);
}
