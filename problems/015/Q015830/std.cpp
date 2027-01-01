#include <bits/stdc++.h>
using namespace std;
const int M = 100000;
int p[M + 1], need[M + 1];
int main()
{
    int n, k, b;
    cin >> n >> k >> b;
    for (int i = 2; i <= M; ++i)
    {
        if (p[i])
            continue;
        for (int j = i; j <= M; j += i)
        {
            if (!p[j])
                p[j] = i;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        int x, y;
        cin >> x >> y;
        y /= gcd(x, y);
        while (y > 1)
        {
            int d = p[y], e = 0;
            while (y % d == 0)
            {
                y /= d;
                ++e;
            }
            need[d] = max(need[d], (e + k - 1) / k);
        }
    }
    int ans = 1;
    for (int i = 2; i <= M; ++i)
    {
        for (int j = 1; j <= need[i]; ++j)
        {
            if (ans > b / i)
            {
                cout << -1;
                return 0;
            }
            ans *= i;
        }
    }
    cout << max(ans, 2);
}
