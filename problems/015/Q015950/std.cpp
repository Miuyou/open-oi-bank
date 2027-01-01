#include <bits/stdc++.h>
using namespace std;
const int M = 999999;
bool bad[M + 1];
int main()
{
    bad[1] = true;
    for (int i = 2; i <= M / i; ++i)
    {
        if (bad[i])
            continue;
        for (int j = i * i; j <= M; j += i)
            bad[j] = true;
    }
    int q;
    cin >> q;
    while (q--)
    {
        int x, l, r;
        cin >> x >> l >> r;
        int cnt = 0, ans = -1;
        for (int w = 1; w <= x; w *= 10)
        {
            int a = x / w % 10;
            for (int b = 0; b <= 9; ++b)
            {
                if (a == b || (x / w < 10 && b == 0))
                    continue;
                int y = x + (b - a) * w;
                if (y < l || y > r || bad[y])
                    continue;
                ++cnt;
                if (ans < 0 || abs(y - x) < abs(ans - x) || (abs(y - x) == abs(ans - x) && y < ans))
                    ans = y;
            }
        }
        cout << cnt << " " << ans << "\n";
    }
}
