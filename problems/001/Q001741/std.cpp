#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int cnt[N];
int main()
{
    int n, m, u, k, v;
    cin >> n >> m >> u >> k >> v;
    int s = 0;
    long long ans = 0;
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s = ((s + x) % m + m) % m;
        int a = (s - u + m) % m, b = (i - v + k) % k;
        ans += cnt[a * k + b];
        cnt[s * k + i % k]++;
    }
    cout << ans;
}
