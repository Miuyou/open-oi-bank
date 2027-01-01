#include <bits/stdc++.h>
using namespace std;
int p[1000010], cnt[1 << 16];
int main()
{
    int n, l, r, k;
    cin >> n >> l >> r >> k;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        p[i] = p[i - 1] ^ x;
        if (i >= l)
            cnt[p[i - l]]++;
        if (i > r)
            cnt[p[i - r - 1]]--;
        ans += cnt[p[i] ^ k];
    }
    cout << ans;
}
