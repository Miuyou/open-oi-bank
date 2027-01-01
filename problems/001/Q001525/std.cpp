#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], tr[N];
int sum(int x)
{
    int s = 0;
    for (; x; x -= x & -x)
        s += tr[x];
    return s;
}
int main()
{
    long long cur = 0;
    scanf("%d", &n);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        cur += i - 1 - sum(a[i]);
        for (int j = a[i]; j <= n; j += j & -j)
            ++tr[j];
    }
    long long ans = cur;
    int id = 1;
    for (int i = 1; i < n; ++i)
    {
        cur += n - sum(a[i]) - sum(a[i] - 1);
        if (cur < ans)
        {
            ans = cur;
            id = i + 1;
        }
    }
    printf("%lld %d\n", ans, id);
}
