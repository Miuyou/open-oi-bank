#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N];
long long pos[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    long long num = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        scanf("%lld", &x);
        int r = (x % m + m) % m, t = (k - r + m) % m;
        num += cnt[t];
        ans += 1LL * cnt[t] * i - pos[t];
        ++cnt[r];
        pos[r] += i;
    }
    cout << num << ' ' << ans;
}
