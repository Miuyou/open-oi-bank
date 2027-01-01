#include <bits/stdc++.h>
using namespace std;
int main()
{
    int h, q;
    cin >> h >> q;
    while (q--)
    {
        long long l, r, ans = 0, cnt = 1;
        scanf("%lld%lld", &l, &r);
        for (int i = 0; i < h; ++i)
        {
            if (l == r && l % 2 == 0)
            {
                ans += 1LL << i;
                cnt *= 2;
            }
            l >>= 1;
            r >>= 1;
        }
        printf("%lld %lld\n", cnt, ans);
    }
}
