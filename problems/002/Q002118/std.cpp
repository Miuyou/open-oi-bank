#include <bits/stdc++.h>
using namespace std;
const int M = 1 << 16;
int cnt[M], pos[M];
int main()
{
    int n, k, s = 0, len = 0;
    cin >> n >> k;
    cnt[0] = 1;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        s ^= x;
        int y = s ^ k;
        ans += cnt[y];
        if (cnt[y])
            len = max(len, i - pos[y]);
        if (!cnt[s])
            pos[s] = i;
        cnt[s]++;
    }
    cout << ans << " " << len;
}
