#include <bits/stdc++.h>
using namespace std;
const int N = 2000010, K = 65536;
uint32_t key[N];
int a[N], b[N], cnt[K];
int main()
{
    int n, x;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &x);
        a[i] = i;
        key[i] = uint32_t(x) ^ (1u << 31);
    }
    for (int j = 0; j < 32; j += 16)
    {
        fill(cnt, cnt + K, 0);
        for (int i = 1; i <= n; ++i)
            cnt[(key[i] >> j) & 65535]++;
        for (int i = 1; i < K; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = n; i >= 1; --i)
            b[cnt[(key[a[i]] >> j) & 65535]--] = a[i];
        copy(b + 1, b + n + 1, a + 1);
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        ans += 1LL * i * a[i];
    cout << ans;
}
