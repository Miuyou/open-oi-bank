#include <bits/stdc++.h>
using namespace std;
int take(int &x, int p)
{
    int e = 0;
    while (x % p == 0)
    {
        x /= p;
        ++e;
    }
    return e;
}
int countWays(int a, int b, int c, int d)
{
    int cnt = 0;
    for (int i = 0; i <= d; ++i)
        if (min(a, i) == b && max(c, i) == d)
            ++cnt;
    return cnt;
}
int solve(int a, int b, int c, int d)
{
    if (a % b || d % c || d % b)
        return 0;
    int ans = 1;
    for (int p = 2; p <= d / p; ++p)
    {
        if (d % p)
            continue;
        int e = take(d, p);
        ans *= countWays(take(a, p), take(b, p), take(c, p), e);
    }
    if (d > 1)
        ans *= countWays(take(a, d), take(b, d), take(c, d), 1);
    return ans;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int a, b, c, d;
        scanf("%d%d%d%d", &a, &b, &c, &d);
        printf("%d\n", solve(a, b, c, d));
    }
}
