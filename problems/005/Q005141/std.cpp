#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
long long f[N];
int q[N];
int main()
{
    int n, l = 0, r = 0;
    long long k;
    cin >> n >> k;
    int ans = n + 1;
    for (int i = 1, x; i <= n; ++i)
    {
        scanf("%d", &x);
        f[i] = f[i - 1] + x;
        while (l <= r && f[i] - f[q[l]] >= k)
            ans = min(ans, i - q[l++]);
        while (l <= r && f[q[r]] >= f[i])
            --r;
        q[++r] = i;
    }
    cout << (ans <= n ? ans : -1);
}
