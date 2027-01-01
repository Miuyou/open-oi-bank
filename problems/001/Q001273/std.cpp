#include <bits/stdc++.h>
using namespace std;
int cnt[19][10];
long long pairs(int n)
{
    return 1LL * n * (n - 1) / 2;
}
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        long long a;
        scanf("%lld", &a);
        int j = 0;
        do
        {
            ++cnt[j][a % 10];
            ++j;
            a /= 10;
        } while (a);
    }
    long long ans = 0;
    for (int j = 0; j < 19; ++j)
    {
        int blank = n;
        ans += pairs(n);
        for (int d = 0; d < 10; ++d)
        {
            ans -= pairs(cnt[j][d]);
            blank -= cnt[j][d];
        }
        ans -= pairs(blank);
    }
    cout << ans;
}
