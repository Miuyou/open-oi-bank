#include <bits/stdc++.h>
using namespace std;
const int M = 1 << 16;
int cnt[M];
long long sum[M];
int main()
{
    int n, p = 0;
    cin >> n;
    cnt[0] = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p ^= x;
        ans += 1LL * (i - 1) * cnt[p] - sum[p];
        ++cnt[p];
        sum[p] += i;
    }
    cout << ans;
}
