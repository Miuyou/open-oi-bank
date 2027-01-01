#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int b[N], cnt;
long long s[N], ans;
void settle(int i)
{
    if (s[i] > b[i])
    {
        ans -= s[i] - b[i];
        ++cnt;
    }
    s[i] = 0;
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    while (q--)
    {
        int i, x;
        scanf("%d%d", &i, &x);
        if (x)
        {
            ans += x;
            s[i] += x - 1;
        }
        else
            settle(i);
    }
    for (int i = 1; i <= n; ++i)
        settle(i);
    printf("%lld %d\n", ans, cnt);
}
