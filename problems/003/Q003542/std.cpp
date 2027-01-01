#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], tag[N];
int main()
{
    int n, q;
    cin >> n >> q;
    int B = sqrt(n);
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    while (q--)
    {
        int l, r, c, ans = 0;
        scanf("%d%d%d", &l, &r, &c);
        l--;
        r--;
        for (int k = l / B; k <= r / B; ++k)
        {
            int L = k * B, R = min(n - 1, L + B - 1);
            if (l <= L && R <= r)
            {
                if (tag[k])
                {
                    if (tag[k] == c)
                        ans += R - L + 1;
                }
                else
                {
                    for (int i = L; i <= R; ++i)
                        ans += a[i] == c;
                }
                tag[k] = c;
            }
            else
            {
                if (tag[k])
                {
                    fill(a + L, a + R + 1, tag[k]);
                    tag[k] = 0;
                }
                for (int i = max(l, L); i <= min(r, R); ++i)
                {
                    ans += a[i] == c;
                    a[i] = c;
                }
            }
        }
        printf("%d\n", ans);
    }
}
