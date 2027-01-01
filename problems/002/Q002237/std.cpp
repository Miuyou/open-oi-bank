#include <bits/stdc++.h>
using namespace std;
int a[300010], b[300010];
map<long long, int> cnt;
int main()
{
    int n, c, v;
    cin >> n >> c >> v;
    long long ans = 0;
    for (int i = 0; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        long long k = 1LL * x * v + y;
        ans += i - a[x] - b[y] + cnt[k];
        a[x]++;
        b[y]++;
        cnt[k]++;
    }
    cout << ans;
}
