#include <bits/stdc++.h>
using namespace std;
long long f[500005];
int q[500005];
int main()
{
    int n, d, l = 0, r = 0;
    cin >> n >> d;
    long long ans = -(1LL << 60);
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        while (l < r && q[l] < i - d)
            ++l;
        f[i] = a;
        if (l < r)
            f[i] += max(0LL, f[q[l]]);
        ans = max(ans, f[i]);
        while (l < r && f[q[r - 1]] <= f[i])
            --r;
        q[r++] = i;
    }
    cout << ans;
}
