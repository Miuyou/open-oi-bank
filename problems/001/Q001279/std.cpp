#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int a[N], b[N];
int main()
{
    int n;
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        for (int x = a[i]; x; x /= 10)
            ans += x % 10;
    }
    ans *= n - 1;
    int w = 1;
    for (int k = 1; k <= 9; ++k)
    {
        w *= 10;
        for (int i = 1; i <= n; ++i)
            b[i] = a[i] % w;
        sort(b + 1, b + n + 1);
        int l = 1, r = n;
        while (l < r)
        {
            if (b[l] + b[r] >= w)
            {
                ans -= 9LL * (r - l);
                --r;
            }
            else
                ++l;
        }
    }
    cout << ans;
}
