#include <bits/stdc++.h>
using namespace std;
const int S = 1 << 15;
int cnt[S], tag[S];
int p[15] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47};
int main()
{
    int n, mask = 0, z = 0;
    cin >> n;
    long long ans = 0;
    cnt[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        if (!x)
        {
            z = i;
            mask = 0;
            tag[0] = z;
            cnt[0] = 1;
            ans += i;
            continue;
        }
        for (int j = 0; j < 15; ++j)
        {
            while (x % p[j] == 0)
            {
                x /= p[j];
                mask ^= 1 << j;
            }
        }
        if (tag[mask] != z)
        {
            tag[mask] = z;
            cnt[mask] = 0;
        }
        ans += z + cnt[mask];
        ++cnt[mask];
    }
    cout << ans;
}
