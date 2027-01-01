#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, m;
    cin >> n >> m;
    long long sum = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        x = (x % m + m) % m;
        ans = (ans + x * sum) % m;
        sum = (sum + x) % m;
    }
    cout << ans;
}
