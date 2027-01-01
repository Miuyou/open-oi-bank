#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int a[N], b[N], cnt[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        scanf("%d", &b[i]);
    long long ans = 0;
    int l = 1;
    for (int r = 1; r <= n; ++r)
    {
        int x;
        scanf("%d", &x);
        a[r] = x;
        cnt[x]++;
        while (cnt[x] > b[x])
            cnt[a[l++]]--;
        ans += r - l + 1;
    }
    cout << ans;
}
