#include <bits/stdc++.h>
using namespace std;
bool have[2000010];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n + 1; ++i)
    {
        int x;
        scanf("%d", &x);
        have[x] = true;
    }
    int ans = 100, x = 0, y = 0;
    for (int i = 1; i <= 2 * n; i += 2)
    {
        int last = 0, p = 0, t = 0;
        for (int j = i; j <= 2 * n; j *= 2, ++t)
            if (have[j])
            {
                if (last && (t - p < ans || (t - p == ans && last < x)))
                {
                    ans = t - p;
                    x = last;
                    y = j;
                }
                last = j;
                p = t;
            }
    }
    cout << ans << " " << x << " " << y << "\n";
}
